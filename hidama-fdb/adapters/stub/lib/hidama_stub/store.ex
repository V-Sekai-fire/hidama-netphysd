defmodule HidamaStub.Store do
  @moduledoc """
  The stub's in-memory relational store. TEST DOUBLE ONLY: it stands in for FoundationDB so the
  Ecto adapter can be built before the hidama server's API exists.

  Rows are FDB key and value bytes, `(space, relation, key columns…)` to `(version, value
  columns…)`, packed with `Hidama.Tuple`, as `domain/spec/Hidama/RelationalStore.lean` lays them
  out. Every commit makes a new immutable snapshot, so a query reads any earlier version, and a
  write log gives commits FDB's read-conflict check.
  """

  use GenServer

  alias Hidama.Tuple
  alias HidamaStub.Kanren

  @meta_layout %{
    name: "schema",
    key_columns: [{"relation", 0x14}, {"version", 0x14}],
    value_columns: [{"name", 0x02}, {"key_columns", 0x05}, {"value_columns", 0x05}]
  }
  @families [0x01, 0x02, 0x05, 0x14, 0x21, 0x26]
  @default_fuel 10_000_000

  def start_link(options), do: GenServer.start_link(__MODULE__, :ok, name: Keyword.get(options, :name, __MODULE__))

  @doc "Empties the store back to the root schema row at version 0 (an Elixir call, not a wire request)."
  def reset(store \\ __MODULE__), do: GenServer.call(store, :reset)

  @doc """
  Remembers the current store, so `restore/1` can return to it: a test harness migrates once and
  restores before each test, since the stub has no SQL sandbox. Elixir calls, not wire requests.
  """
  def checkpoint(store \\ __MODULE__), do: GenServer.call(store, :checkpoint)
  def restore(store \\ __MODULE__), do: GenServer.call(store, :restore)

  @doc "The snapshot at `read_version` (`:latest` for the newest)."
  def snapshot(store, read_version), do: GenServer.call(store, {:snapshot, read_version})

  @doc "Runs a commit request inside the store process, so commits are serial."
  def commit(store, request), do: GenServer.call(store, {:commit, request})

  @impl GenServer
  def init(:ok), do: {:ok, empty()}

  defp empty, do: %{version: 0, snapshots: %{0 => :gb_trees.empty()}, writes: []}

  @impl GenServer
  def handle_call(:reset, _from, _state), do: {:reply, :ok, empty()}
  def handle_call(:checkpoint, _from, state), do: {:reply, :ok, Map.put(state, :checkpoint, Map.delete(state, :checkpoint))}

  def handle_call(:restore, _from, state) do
    case Map.fetch(state, :checkpoint) do
      {:ok, saved} -> {:reply, :ok, Map.put(saved, :checkpoint, saved)}
      :error -> {:reply, {:error, :no_checkpoint}, state}
    end
  end


  def handle_call({:snapshot, :latest}, _from, state),
    do: {:reply, {:ok, state.version, Map.fetch!(state.snapshots, state.version)}, state}

  def handle_call({:snapshot, read_version}, _from, state) do
    case Map.fetch(state.snapshots, read_version) do
      {:ok, tree} -> {:reply, {:ok, read_version, tree}, state}
      :error -> {:reply, {:error, "transaction_too_old", []}, state}
    end
  end

  def handle_call({:commit, {space, variables, options, checks, operations}}, _from, state) do
    case run_commit(state, space, variables, options, checks, operations) do
      {:ok, tree, written, allocated} ->
        version = state.version + 1

        next = %{
          state
          | version: version,
            snapshots: Map.put(state.snapshots, version, tree),
            writes: [{version, written} | state.writes]
        }

        {:reply, {:ok, version, allocated}, next}

      {:error, code, detail} ->
        {:reply, {:error, code, detail}, state}
    end
  end

  ## Reads, shared by queries and commit checks.

  @doc "An evaluation environment over one snapshot."
  def environment(tree, space, options) do
    fuel = :counters.new(1, [])
    :counters.put(fuel, 1, Keyword.get(options, :fuel, @default_fuel))
    %{tree: tree, space: space, fuel: fuel}
  end

  @doc "The rows of `relation` in the environment's space whose key starts with `prefix`, in key order."
  def read_prefix(environment, relation, prefix) do
    start = Tuple.pack!([environment.space, relation | prefix])
    record_read(start)

    rows_from(:gb_trees.iterator_from(start, environment.tree), start)
    |> Enum.map(fn {key, value} ->
      {:ok, [_space, _relation | key_columns]} = Tuple.unpack(key)
      {:ok, [_version | value_columns]} = Tuple.unpack(value)
      {key_columns, value_columns}
    end)
  end

  defp rows_from(iterator, prefix) do
    case :gb_trees.next(iterator) do
      {key, value, next} ->
        case :binary.longest_common_prefix([key, prefix]) == byte_size(prefix) do
          true -> [{key, value} | rows_from(next, prefix)]
          false -> []
        end

      :none ->
        []
    end
  end

  # A commit's checks record every range they read; those are its read-conflict ranges.
  defp record_read(prefix) do
    case Process.get(:hidama_stub_reads) do
      nil -> :ok
      reads -> Process.put(:hidama_stub_reads, [prefix | reads])
    end
  end

  @doc "The layouts of `relation` in `space`, by version; relation 0 is the meta-schema."
  def layouts(tree, space, relation) do
    catalog_space = catalog_space(space, relation)
    meta = %{0 => @meta_layout}

    from_rows =
      rows_from(:gb_trees.iterator_from(Tuple.pack!([catalog_space, 0, relation]), tree), Tuple.pack!([catalog_space, 0, relation]))
      |> Map.new(fn {key, value} ->
        {:ok, [_space, 0, ^relation, version]} = Tuple.unpack(key)
        {:ok, [_meta_version | columns]} = Tuple.unpack(value)
        {:ok, layout} = layout_of(columns)
        {version, layout}
      end)

    case relation do
      0 -> Map.merge(from_rows, meta)
      _other -> from_rows
    end
  end

  def catalogued?(tree, space, relation), do: map_size(layouts(tree, space, relation)) > 0

  defp catalog_space(_space, relation) when relation <= 0, do: 0
  defp catalog_space(space, _relation), do: space

  defp layout_of([name, key_columns, value_columns | _appended])
       when :erlang.is_binary(name) and :erlang.is_list(key_columns) and :erlang.is_list(value_columns) do
    with {:ok, keys} <- columns_of(key_columns),
         {:ok, values} <- columns_of(value_columns) do
      {:ok, %{name: name, key_columns: keys, value_columns: values}}
    end
  end

  defp layout_of(_columns), do: :error

  defp columns_of(columns) do
    Enum.reduce_while(columns, {:ok, []}, fn
      [name, family], {:ok, acc} when :erlang.is_binary(name) and family in @families ->
        {:cont, {:ok, acc ++ [{name, family}]}}

      _other, _acc ->
        {:halt, :error}
    end)
  end

  ## Commits

  defp run_commit(state, space, variables, options, checks, operations) do
    read_version = Keyword.get(options, :read_version, state.version)
    tree = Map.fetch!(state.snapshots, state.version)

    with :ok <- run_checks(state, tree, space, read_version, checks),
         {:ok, next_tree, written, bindings} <- apply_operations(tree, space, variables, operations, [], %{}) do
      {:ok, next_tree, written, Enum.map(Enum.sort(Map.keys(bindings)), &Map.fetch!(bindings, &1))}
    end
  end

  defp run_checks(state, tree, space, read_version, checks) do
    checks
    |> Enum.with_index()
    |> Enum.reduce_while(:ok, fn {{kind, goal}, index}, :ok ->
      Process.put(:hidama_stub_reads, [])
      environment = environment(tree, space, [])
      result = Kanren.take(environment, Kanren.run(environment, 0, goal), 1)
      reads = Process.delete(:hidama_stub_reads)

      case {result, kind, conflicts?(state, read_version, reads)} do
        {{:error, reason}, _kind, _conflict} -> {:halt, {:error, Atom.to_string(reason), []}}
        {_result, _kind, true} -> {:halt, {:error, "conflict", []}}
        {{:ok, [_answer], _rest}, "none", false} -> {:halt, {:error, "check_failed", [index]}}
        {{:ok, [], _rest}, "some", false} -> {:halt, {:error, "check_failed", [index]}}
        {{:ok, _answers, _rest}, _kind, false} -> {:cont, :ok}
      end
    end)
  end

  defp conflicts?(state, read_version, reads) do
    Enum.any?(state.writes, fn {version, written} ->
      version > read_version and
        Enum.any?(written, fn written_prefix -> Enum.any?(reads, &overlaps?(&1, written_prefix)) end)
    end)
  end

  # A written key or cleared prefix overlaps a read prefix when one starts with the other.
  defp overlaps?(left, right) do
    shorter = min(byte_size(left), byte_size(right))
    binary_part(left, 0, shorter) == binary_part(right, 0, shorter)
  end

  defp apply_operations(tree, _space, _variables, [], written, bindings), do: {:ok, tree, written, bindings}

  defp apply_operations(tree, space, variables, [operation | rest], written, bindings) do
    case apply_operation(tree, space, variables, operation, bindings) do
      {:ok, next_tree, writes, next_bindings} ->
        apply_operations(next_tree, space, variables, rest, writes ++ written, next_bindings)

      {:error, code, detail} ->
        {:error, code, detail}
    end
  end

  defp apply_operation(tree, space, _variables, {:allocate, level, relation}, bindings) do
    prefix = Tuple.pack!([space, relation])

    largest =
      rows_from(:gb_trees.iterator_from(prefix, tree), prefix)
      |> Enum.flat_map(fn {key, _value} ->
        case Tuple.unpack(key) do
          {:ok, [_space, _relation, first | _rest]} when :erlang.is_integer(first) -> [first]
          _other -> []
        end
      end)
      |> Enum.max(fn -> 0 end)

    {:ok, tree, [prefix], Map.put(bindings, level, largest + 1)}
  end

  defp apply_operation(tree, space, _variables, {:assert, relation, keys, values}, bindings) do
    with {:ok, key_elements} <- ground(keys, bindings),
         {:ok, value_elements} <- ground(values, bindings),
         {:ok, version, layout} <- latest_layout(tree, space, relation),
         :ok <- conforms(relation, layout, key_elements, value_elements),
         :ok <- catalog_add(tree, space, relation, key_elements, value_elements) do
      key = Tuple.pack!([space, relation | key_elements])
      {:ok, :gb_trees.enter(key, Tuple.pack!([version | value_elements]), tree), [key], bindings}
    end
  end

  defp apply_operation(_tree, _space, _variables, {:retract, 0, keys}, _bindings),
    do: {:error, "catalog_refused", Enum.map(keys, &atom_value/1)}

  defp apply_operation(tree, space, _variables, {:retract, relation, keys}, bindings) do
    with {:ok, key_elements} <- ground(keys, bindings),
         {:ok, _version, _layout} <- latest_layout(tree, space, relation) do
      key = Tuple.pack!([space, relation | key_elements])
      {:ok, :gb_trees.delete_any(key, tree), [key], bindings}
    end
  end

  defp apply_operation(_tree, _space, _variables, {:retract_prefix, 0, _keys}, _bindings),
    do: {:error, "catalog_refused", [0]}

  defp apply_operation(tree, space, _variables, {:retract_prefix, relation, keys}, bindings) do
    with {:ok, key_elements} <- ground(keys, bindings),
         {:ok, _version, _layout} <- latest_layout(tree, space, relation) do
      prefix = Tuple.pack!([space, relation | key_elements])

      cleared =
        rows_from(:gb_trees.iterator_from(prefix, tree), prefix)
        |> Enum.reduce(tree, fn {key, _value}, acc -> :gb_trees.delete_any(key, acc) end)

      {:ok, cleared, [prefix], bindings}
    end
  end

  defp atom_value({:atom, element}), do: element
  defp atom_value(_other), do: []

  defp ground(terms, bindings) do
    Enum.reduce_while(terms, {:ok, []}, fn
      {:atom, element}, {:ok, acc} ->
        {:cont, {:ok, acc ++ [element]}}

      {:level, level}, {:ok, acc} ->
        case Map.fetch(bindings, level) do
          {:ok, value} -> {:cont, {:ok, acc ++ [value]}}
          :error -> {:halt, {:error, "instantiation", []}}
        end

      _pair, _acc ->
        {:halt, {:error, "instantiation", []}}
    end)
  end

  defp latest_layout(tree, space, relation) do
    case layouts(tree, space, relation) do
      empty when map_size(empty) == 0 ->
        {:error, "unknown_relation", [relation]}

      layouts ->
        version = layouts |> Map.keys() |> Enum.max()
        {:ok, version, Map.fetch!(layouts, version)}
    end
  end

  defp conforms(relation, layout, keys, values) do
    case families_match?(layout.key_columns, keys) and families_match?(layout.value_columns, values) do
      true -> :ok
      false -> {:error, "nonconforming", [relation]}
    end
  end

  defp families_match?(columns, elements) do
    length(columns) == length(elements) and
      Enum.all?(Enum.zip(columns, elements), fn {{_name, family}, element} -> family_of(element) == family end)
  end

  defp family_of({:bytes, _value}), do: 0x01
  defp family_of(value) when :erlang.is_binary(value), do: 0x02
  defp family_of(value) when :erlang.is_list(value), do: 0x05
  defp family_of(value) when :erlang.is_integer(value), do: 0x14
  defp family_of({:double, _bits}), do: 0x21
  defp family_of(value) when :erlang.is_boolean(value), do: 0x26

  # Catalog.add of RelationalStore.lean, for rows of relation 0.
  defp catalog_add(tree, space, 0, [relation, version], values) do
    existing = layouts(tree, space, relation)

    with {:ok, layout} <- layout_of(values),
         true <- space == catalog_space(space, relation),
         false <- Map.has_key?(existing, version),
         true <- Enum.all?(Map.values(existing), &(&1.key_columns == layout.key_columns)),
         true <- relation != 0 or meta_extension?(layout) do
      :ok
    else
      _refused -> {:error, "catalog_refused", [relation, version]}
    end
  end

  defp catalog_add(_tree, _space, _relation, _keys, _values), do: :ok

  defp meta_extension?(layout) do
    layout.key_columns == @meta_layout.key_columns and
      List.starts_with?(layout.value_columns, @meta_layout.value_columns)
  end
end
