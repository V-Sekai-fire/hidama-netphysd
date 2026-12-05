defmodule HidamaStub.Kanren do
  @moduledoc """
  A small microKanren (Hemann and Friedman 2013) over the stub's in-memory store. TEST DOUBLE ONLY:
  the kernel of record is V-Sekai-fire/hidama-netphysd#57's.

  Internal terms are `{:atom, element}`, `{:var, id}` and `{:pair, car, cdr}`. A stream is `[]`, a
  list cell `[state | stream]`, a suspension (a zero-arity function), or `{:error, reason}`, which
  ends every stream it reaches (the workspace does not throw). Suspensions sit at `relation` and
  `fresh`; forcing one costs one unit of fuel.
  """

  alias HidamaStub.Store

  @operators ["<", "<=", ">", ">=", "!="]
  @rule_relation -1

  ## Parsing: wire goals into checked goals with de Bruijn levels.

  @doc """
  Checks a wire goal at `depth` variables in scope, and that every relation it names is catalogued.
  Answers `{:ok, goal}` or `{:error, code, detail}`.
  """
  def parse_goal(goal, depth, catalog_check) do
    case goal do
      ["==", left, right] ->
        with {:ok, left_term} <- parse_term(left, depth),
             {:ok, right_term} <- parse_term(right, depth),
             do: {:ok, {:unify, left_term, right_term}}

      ["fresh", count, body] when :erlang.is_integer(count) and count >= 0 ->
        with {:ok, parsed} <- parse_goal(body, depth + count, catalog_check),
             do: {:ok, {:fresh, count, parsed}}

      ["conj" | goals] ->
        with {:ok, parsed} <- parse_goals(goals, depth, catalog_check), do: {:ok, {:conj, parsed}}

      ["disj" | goals] ->
        with {:ok, parsed} <- parse_goals(goals, depth, catalog_check), do: {:ok, {:disj, parsed}}

      ["relation", id, keys, values]
      when :erlang.is_integer(id) and :erlang.is_list(keys) and :erlang.is_list(values) ->
        with :ok <- catalog_check.(id),
             {:ok, key_terms} <- parse_terms(keys, depth),
             {:ok, value_terms} <- parse_terms(values, depth),
             do: {:ok, {:relation, id, key_terms, value_terms}}

      ["not", body] ->
        with {:ok, parsed} <- parse_goal(body, depth, catalog_check), do: {:ok, {:not, parsed}}

      ["compare", operator, left, right] when operator in @operators ->
        with {:ok, left_term} <- parse_term(left, depth),
             {:ok, right_term} <- parse_term(right, depth),
             do: {:ok, {:compare, operator, left_term, right_term}}

      ["collect", count, template, body, list] when :erlang.is_integer(count) and count >= 0 ->
        with {:ok, template_term} <- parse_term(template, depth + count),
             {:ok, parsed} <- parse_goal(body, depth + count, catalog_check),
             {:ok, list_term} <- parse_term(list, depth),
             do: {:ok, {:collect, count, template_term, parsed, list_term}}

      [tag | _rest] when :erlang.is_binary(tag) and tag not in ["==", "fresh", "conj", "disj", "relation", "not", "compare", "collect"] ->
        {:error, "unsupported", [tag]}

      _malformed ->
        {:error, "malformed", []}
    end
  end

  defp parse_goals(goals, depth, catalog_check) do
    Enum.reduce_while(goals, {:ok, []}, fn goal, {:ok, acc} ->
      case parse_goal(goal, depth, catalog_check) do
        {:ok, parsed} -> {:cont, {:ok, acc ++ [parsed]}}
        error -> {:halt, error}
      end
    end)
  end

  @doc "Parses one wire term at `depth` variables in scope."
  def parse_term(term, depth) do
    case term do
      [0, element] -> {:ok, {:atom, element}}
      [1, level] when :erlang.is_integer(level) and level >= 0 and level < depth -> {:ok, {:level, level}}
      [2, car, cdr] ->
        with {:ok, car_term} <- parse_term(car, depth),
             {:ok, cdr_term} <- parse_term(cdr, depth),
             do: {:ok, {:pair, car_term, cdr_term}}

      _malformed ->
        {:error, "malformed", []}
    end
  end

  def parse_terms(terms, depth) when :erlang.is_list(terms) do
    Enum.reduce_while(terms, {:ok, []}, fn term, {:ok, acc} ->
      case parse_term(term, depth) do
        {:ok, parsed} -> {:cont, {:ok, acc ++ [parsed]}}
        error -> {:halt, error}
      end
    end)
  end

  def parse_terms(_terms, _depth), do: {:error, "malformed", []}

  ## Evaluation

  @doc """
  The answers of `goal` with `variables` fresh variables, as a lazy pull: `take(environment, ...)`.
  The environment holds the snapshot, the space, the fuel counter and the read ranges.
  """
  def run(environment, variables, goal) do
    levels = Enum.to_list(0..(variables - 1)//1)
    state = {%{}, variables}
    evaluate(goal, levels, environment).(state)
  end

  @doc """
  Pulls up to `count` answers (or `:all`) from a stream. Answers `{:ok, states, rest}` or `{:error, reason}`.
  """
  def take(_environment, stream, 0), do: {:ok, [], stream}
  def take(_environment, [], _count), do: {:ok, [], []}

  def take(environment, stream, count) do
    case stream do
      [] ->
        {:ok, [], []}

      {:error, reason} ->
        {:error, reason}

      [state | rest] ->
        with {:ok, states, remainder} <- take(environment, rest, one_fewer(count)),
             do: {:ok, [state | states], remainder}

      suspension when :erlang.is_function(suspension, 0) ->
        case spend_fuel(environment) do
          :ok -> take(environment, suspension.(), count)
          :exhausted -> {:error, :fuel_exhausted}
        end
    end
  end

  defp one_fewer(:all), do: :all
  defp one_fewer(count), do: count - 1

  defp spend_fuel(%{fuel: counter}) do
    case :counters.get(counter, 1) do
      remaining when remaining > 0 ->
        :counters.sub(counter, 1, 1)
        :ok

      _none ->
        :exhausted
    end
  end

  defp evaluate({:unify, left, right}, levels, _environment) do
    fn {substitution, counter} ->
      case unify(resolve(left, levels), resolve(right, levels), substitution) do
        {:ok, extended} -> [{extended, counter}]
        :fail -> []
      end
    end
  end

  defp evaluate({:fresh, count, body}, levels, environment) do
    fn {substitution, counter} ->
      fn ->
        new_levels = levels ++ Enum.to_list(counter..(counter + count - 1)//1)
        evaluate(body, new_levels, environment).({substitution, counter + count})
      end
    end
  end

  defp evaluate({:conj, []}, _levels, _environment), do: fn state -> [state] end

  defp evaluate({:conj, [first | rest]}, levels, environment) do
    first_goal = evaluate(first, levels, environment)
    rest_goal = evaluate({:conj, rest}, levels, environment)
    fn state -> bind(first_goal.(state), rest_goal) end
  end

  defp evaluate({:disj, []}, _levels, _environment), do: fn _state -> [] end
  defp evaluate({:disj, [only]}, levels, environment), do: evaluate(only, levels, environment)

  defp evaluate({:disj, [first | rest]}, levels, environment) do
    first_goal = evaluate(first, levels, environment)
    rest_goal = evaluate({:disj, rest}, levels, environment)
    fn state -> mplus(first_goal.(state), rest_goal.(state)) end
  end

  @doc "A stored rule row as a clause goal over the call's arguments."
  def clause_goal({[_relation, _clause], [variables, head, body]}, arguments) do
    {:ok, head_terms} = parse_terms(head, variables)
    {:ok, body_goal} = parse_goal(body, variables, fn _relation -> :ok end)
    {:clause, variables, head_terms, arguments, body_goal}
  end

  @doc "Whether a rule row's value `(variables, head, body)` parses at depth `variables`."
  def valid_rule?([variables, head, body]) when :erlang.is_integer(variables) and variables >= 0,
    do: match?({:ok, _terms}, parse_terms(head, variables)) and match?({:ok, _goal}, parse_goal(body, variables, fn _relation -> :ok end))

  def valid_rule?(_value), do: false

  defp evaluate({:relation, id, keys, values}, levels, environment) do
    fn {substitution, counter} ->
      fn ->
        key_terms = Enum.map(keys, &walk(resolve(&1, levels), substitution))
        value_terms = Enum.map(values, &walk(resolve(&1, levels), substitution))
        prefix = ground_prefix(key_terms)
        rows = Store.read_prefix(environment, id, prefix)

        facts =
          Enum.flat_map(rows, fn {row_keys, row_values} ->
            with true <- length(row_keys) == length(key_terms) and length(row_values) == length(value_terms),
                 {:ok, extended} <- unify_all(key_terms ++ value_terms, Enum.map(row_keys ++ row_values, &{:atom, &1}), substitution) do
              [{extended, counter}]
            else
              _no_match -> []
            end
          end)

        # Facts first, then each clause of the relation's rules, interleaved.
        clauses = Enum.map(Store.read_prefix(environment, @rule_relation, [id]), &clause_goal(&1, key_terms ++ value_terms))
        mplus(facts, evaluate({:disj, clauses}, [], environment).({substitution, counter}))
      end
    end
  end

  defp evaluate({:clause, variables, head, arguments, body}, _levels, environment) do
    fn {substitution, counter} ->
      clause_levels = Enum.to_list(counter..(counter + variables - 1)//1)
      bound = Enum.zip_with(head, arguments, fn head_term, argument -> {:unify, head_term, {:term, argument}} end)
      evaluate({:conj, bound ++ [body]}, clause_levels, environment).({substitution, counter + variables})
    end
  end

  defp evaluate({:collect, count, template, body, list}, levels, environment) do
    fn {substitution, counter} ->
      inner_levels = levels ++ Enum.to_list(counter..(counter + count - 1)//1)

      case take(environment, evaluate(body, inner_levels, environment).({substitution, counter + count}), :all) do
        {:ok, answers, _rest} ->
          items = Enum.map(answers, fn {answer_substitution, _counter} -> walk_deep(resolve(template, inner_levels), answer_substitution) end)
          collected = Enum.reduce(Enum.reverse(items), {:atom, []}, fn item, tail -> {:pair, item, tail} end)
          next_counter = Enum.reduce(answers, counter + count, fn {_substitution, answer_counter}, acc -> max(acc, answer_counter) end)

          case unify(resolve(list, levels), collected, substitution) do
            {:ok, extended} -> [{extended, next_counter}]
            :fail -> []
          end

        {:error, reason} ->
          {:error, reason}
      end
    end
  end

  defp evaluate({:not, body}, levels, environment) do
    body_goal = evaluate(body, levels, environment)

    fn state ->
      case take(environment, body_goal.(state), 1) do
        {:ok, [], _rest} -> [state]
        {:ok, [_answer], _rest} -> []
        {:error, reason} -> {:error, reason}
      end
    end
  end

  defp evaluate({:compare, operator, left, right}, levels, _environment) do
    fn {substitution, _counter} = state ->
      case {walk(resolve(left, levels), substitution), walk(resolve(right, levels), substitution)} do
        {{:atom, left_element}, {:atom, right_element}} ->
          case compare_atoms(operator, Hidama.Tuple.pack!([left_element]), Hidama.Tuple.pack!([right_element])) do
            true -> [state]
            false -> []
          end

        _not_ground ->
          {:error, :instantiation}
      end
    end
  end

  defp compare_atoms("<", left, right), do: left < right
  defp compare_atoms("<=", left, right), do: left <= right
  defp compare_atoms(">", left, right), do: left > right
  defp compare_atoms(">=", left, right), do: left >= right
  defp compare_atoms("!=", left, right), do: left != right

  # mplus swaps when its first stream is immature: this is the interleaving.
  defp mplus([], second), do: second
  defp mplus({:error, reason}, _second), do: {:error, reason}
  defp mplus([state | rest], second), do: [state | mplus(rest, second)]
  defp mplus(suspension, second) when :erlang.is_function(suspension, 0), do: fn -> mplus(second, suspension.()) end

  defp bind([], _goal), do: []
  defp bind({:error, reason}, _goal), do: {:error, reason}
  defp bind([state | rest], goal), do: mplus(goal.(state), bind(rest, goal))
  defp bind(suspension, goal) when :erlang.is_function(suspension, 0), do: fn -> bind(suspension.(), goal) end

  defp ground_prefix([{:atom, element} | rest]), do: [element | ground_prefix(rest)]
  defp ground_prefix(_rest), do: []

  def resolve({:level, level}, levels), do: {:var, Enum.at(levels, level)}
  def resolve({:term, term}, _levels), do: term
  def resolve({:pair, car, cdr}, levels), do: {:pair, resolve(car, levels), resolve(cdr, levels)}
  def resolve(term, _levels), do: term

  def walk({:var, _id} = variable, substitution) do
    case Map.fetch(substitution, variable) do
      {:ok, bound} -> walk(bound, substitution)
      :error -> variable
    end
  end

  def walk(term, _substitution), do: term

  def walk_deep(term, substitution) do
    case walk(term, substitution) do
      {:pair, car, cdr} -> {:pair, walk_deep(car, substitution), walk_deep(cdr, substitution)}
      other -> other
    end
  end

  defp unify(left, right, substitution) do
    case {walk(left, substitution), walk(right, substitution)} do
      {same, same} -> {:ok, substitution}
      {{:var, _id} = variable, other} -> {:ok, Map.put(substitution, variable, other)}
      {other, {:var, _id} = variable} -> {:ok, Map.put(substitution, variable, other)}
      {{:pair, left_car, left_cdr}, {:pair, right_car, right_cdr}} -> unify_all([left_car, left_cdr], [right_car, right_cdr], substitution)
      {{:atom, left_element}, {:atom, right_element}} -> atoms_equal(left_element, right_element, substitution)
      _different -> :fail
    end
  end

  # Atoms are equal when their packed bytes are, so 1 and 1.0 never unify.
  defp atoms_equal(left, right, substitution) do
    case Hidama.Tuple.pack!([left]) == Hidama.Tuple.pack!([right]) do
      true -> {:ok, substitution}
      false -> :fail
    end
  end

  defp unify_all([], [], substitution), do: {:ok, substitution}

  defp unify_all([left | lefts], [right | rights], substitution) do
    case unify(left, right, substitution) do
      {:ok, extended} -> unify_all(lefts, rights, extended)
      :fail -> :fail
    end
  end

  @doc "Reifies projection terms: unbound variables become `(1, k)` in order of first appearance."
  def reify(projection, levels_count, {substitution, _counter}) do
    levels = Enum.to_list(0..(levels_count - 1)//1)
    terms = Enum.map(projection, &walk_deep(resolve(&1, levels), substitution))

    {wire_terms, _names} =
      Enum.map_reduce(terms, %{}, fn term, names -> to_wire(term, names) end)

    wire_terms
  end

  defp to_wire({:atom, element}, names), do: {[0, element], names}

  defp to_wire({:var, _id} = variable, names) do
    case Map.fetch(names, variable) do
      {:ok, index} -> {[1, index], names}
      :error -> {[1, map_size(names)], Map.put(names, variable, map_size(names))}
    end
  end

  defp to_wire({:pair, car, cdr}, names) do
    {car_wire, after_car} = to_wire(car, names)
    {cdr_wire, after_cdr} = to_wire(cdr, after_car)
    {[2, car_wire, cdr_wire], after_cdr}
  end
end
