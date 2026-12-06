defmodule Hidama.Layout do
  @moduledoc """
  How an Ecto table lies in the store (`docs/design/ecto-adapter-layout.md`): one relation per
  table, in ETNF; its key columns are the primary key (or a hidden `_row` integer when the table has
  none); every other column is an option, the nested tuple `()` for nil or `(value)` for a value.
  The `schema` row of the relation records the layout, so a table is created by a catalog commit.
  """

  alias Hidama.{EctoAdapter, Wire}

  @row_key "_row"
  @epoch_date ~D[1970-01-01]
  @epoch_naive ~N[1970-01-01 00:00:00.000000]

  defstruct [:id, :name, :key_columns, :value_columns]

  @doc "Fields or filters keyed by column name strings."
  def by_name(fields), do: Map.new(fields, fn {name, value} -> {to_string(name), value} end)

  def relation_name(nil, source), do: source
  def relation_name(prefix, source), do: "#{prefix}.#{source}"

  @doc "The latest catalogued layout of the relation named `name` in the adapter's space."
  def lookup(adapter_meta, name) do
    goal = Wire.relation(0, [Wire.variable(0), Wire.variable(1)], [Wire.atom(name), Wire.variable(2), Wire.variable(3)])
    {:ok, answers, _read_version} = EctoAdapter.query_catalog(adapter_meta, Wire.query(adapter_meta.space, 4, goal, Enum.map(0..3, &Wire.variable/1)))

    case Enum.max_by(answers, fn [_id, [0, version] | _rest] -> version end, fn -> nil end) do
      nil ->
        :error

      [[0, id], _version, [0, key_columns], [0, value_columns]] ->
        {:ok,
         %__MODULE__{
           id: id,
           name: name,
           key_columns: Enum.map(key_columns, fn [column, family] -> {column, family} end),
           value_columns: Enum.map(value_columns, fn [column, _family] -> column end)
         }}
    end
  end

  @doc "Catalogues a new relation for an Ecto `create table`: allocate an id, assert its schema row."
  def create(adapter_meta, name, columns) do
    added = for {:add, column, type, options} <- columns, do: {Atom.to_string(column), type, options}

    key_columns =
      case for({column, type, options} <- added, Keyword.get(options, :primary_key, false), do: [column, family(type)]) do
        [] -> [[@row_key, 0x14]]
        keys -> keys
      end

    key_names = Enum.map(key_columns, &hd/1)
    value_columns = for {column, _type, _options} <- added, column not in key_names, do: [column, 0x05]
    taken = Wire.check("none", Wire.fresh(4, Wire.relation(0, [Wire.variable(0), Wire.variable(1)], [Wire.atom(name), Wire.variable(2), Wire.variable(3)])))

    operations = [
      Wire.allocate(0, 0),
      Wire.assert(0, [Wire.variable(0), Wire.atom(0)], [Wire.atom(name), Wire.atom(key_columns), Wire.atom(value_columns)])
    ]

    case EctoAdapter.commit_catalog(adapter_meta, 1, [taken], operations) do
      {:ok, _allocated} -> :ok
      {:error, "check_failed", _detail} -> :ok
    end
  end

  @doc "The tuple family of an Ecto migration type (the table in ecto-adapter-layout.md)."
  def family(type) do
    case type do
      %Ecto.Migration.Reference{type: reference_type} -> family(reference_type)
      integer when integer in [:id, :serial, :bigserial, :integer, :bigint, :smallint] -> 0x14
      text when text in [:string, :text, :varchar, :citext, :decimal, :numeric, :map, :jsonb, :json] -> 0x02
      bytes when bytes in [:binary, :binary_id, :uuid, :bytea, :bitstring, :bit] -> 0x01
      :boolean -> 0x26
      float when float in [:float, :real, :double] -> 0x21
      {:array, _element} -> 0x05
      {:map, _value} -> 0x02
      _time -> 0x14
    end
  end

  @doc """
  The key and option values of a row from its fields (column name strings or atoms to elements).
  `allocate` is true when the key is a single integer the server allocates.
  """
  def row_of_fields(%__MODULE__{} = relation, fields) do
    by_name = Map.new(fields, fn {name, value} -> {to_string(name), value} end)
    key = Enum.map(relation.key_columns, fn {column, _family} -> Map.get(by_name, column) end)

    allocate =
      case {key, relation.key_columns} do
        {[nil], [{_column, 0x14}]} -> true
        _given -> nil
      end

    values =
      Enum.map(relation.value_columns, fn column ->
        case Map.get(by_name, column) do
          nil -> []
          value -> [value]
        end
      end)

    %{key: key, values: values, allocate: allocate, row: by_name}
  end

  @doc "Puts each allocated key into its row, in order."
  def fill_allocated(relation, plans, allocated) do
    [{key_column, _family}] = Enum.take(relation.key_columns, 1)

    {rows, []} =
      Enum.map_reduce(plans, allocated, fn
        %{allocate: true, row: row}, [value | rest] -> {Map.put(row, key_column, value), rest}
        %{row: row}, rest -> {row, rest}
      end)

    rows
  end

  @doc "A goal true when the row with `key` exists, whatever its values."
  def row_goal(relation, key) do
    count = length(relation.value_columns)
    Wire.fresh(count, Wire.relation(relation.id, key, Enum.map(0..(count - 1)//1, &Wire.variable/1)))
  end

  @doc "A goal true when the row is exactly as read."
  def exact_row_goal(relation, row) do
    plan = row_of_fields(relation, row)
    Wire.relation(relation.id, Enum.map(plan.key, &Wire.atom/1), Enum.map(plan.values, &Wire.atom/1))
  end

  @doc """
  A goal over one variable per column (keys, then values) that binds the columns in `equalities`
  (column name to element, nil for an absent value) before reading, so a bound key is a point read.
  """
  def match_goal(relation, equalities) do
    columns = Enum.map(relation.key_columns, &elem(&1, 0)) ++ relation.value_columns
    key_count = length(relation.key_columns)

    bindings =
      for {column, index} <- Enum.with_index(columns), Map.has_key?(equalities, column) do
        value = Map.fetch!(equalities, column)

        element =
          case {index < key_count, value} do
            {true, key_value} -> key_value
            {false, nil} -> []
            {false, present} -> [present]
          end

        Wire.unify(Wire.variable(index), Wire.atom(element))
      end

    variables = Enum.map(0..(length(columns) - 1)//1, &Wire.variable/1)
    {keys, values} = Enum.split(variables, key_count)
    {Wire.conj(bindings ++ [Wire.relation(relation.id, keys, values)]), length(columns)}
  end

  @doc "A row (column name to element, nil when absent) from one reified answer."
  def row_of_answer(relation, answer) do
    {keys, values} = Enum.split(answer, length(relation.key_columns))
    key_pairs = Enum.zip_with(relation.key_columns, keys, fn {column, _family}, [0, element] -> {column, element} end)

    value_pairs =
      Enum.zip_with(relation.value_columns, values, fn
        column, [0, []] -> {column, nil}
        column, [0, [element]] -> {column, element}
      end)

    Map.new(key_pairs ++ value_pairs)
  end

  @doc "An element as Ecto receives it, before its loaders: bytes and doubles unwrapped."
  def decode({:bytes, value}), do: value
  def decode({:double, bits}), do: <<bits::unsigned-big-64>> |> then(fn <<value::float-big-64>> -> value end)
  def decode(list) when :erlang.is_list(list), do: Enum.map(list, &decode/1)
  def decode(value), do: value

  ## Time: integers in tuple order, so comparisons on them are tuple comparisons.

  def date_to_days(%Date{} = date), do: {:ok, Date.diff(date, @epoch_date)}
  def days_to_date(days) when :erlang.is_integer(days), do: {:ok, Date.add(@epoch_date, days)}

  def time_to_microseconds(%Time{} = time) do
    {seconds, microseconds} = Time.to_seconds_after_midnight(time)
    {:ok, seconds * 1_000_000 + microseconds}
  end

  def microseconds_to_time(value) when :erlang.is_integer(value),
    do: {:ok, Time.from_seconds_after_midnight(div(value, 1_000_000), {rem(value, 1_000_000), 6})}

  def naive_to_microseconds(%NaiveDateTime{} = value), do: {:ok, NaiveDateTime.diff(value, @epoch_naive, :microsecond)}
  def microseconds_to_naive(value) when :erlang.is_integer(value), do: {:ok, NaiveDateTime.add(@epoch_naive, value, :microsecond)}
  def utc_to_microseconds(%DateTime{} = value), do: {:ok, DateTime.to_unix(value, :microsecond)}
  def microseconds_to_utc(value) when :erlang.is_integer(value), do: DateTime.from_unix(value, :microsecond)
end
