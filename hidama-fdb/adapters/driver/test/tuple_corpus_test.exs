defmodule Hidama.TupleCorpusTest do
  use ExUnit.Case, async: true

  alias Hidama.Tuple

  @corpus Path.expand("../../../domain/spec/corpus/store-tuple-v1.txt", __DIR__)
  @external_resource @corpus

  # The element syntax of the corpora: b:<hex>, s:<hex>, i:<decimal>, d:<hex>, false, true, (…).
  def parse_tuple("(" <> rest) do
    {elements, ""} = parse_elements(rest, [])
    elements
  end

  defp parse_elements(")" <> rest, acc), do: {Enum.reverse(acc), rest}
  defp parse_elements(" " <> rest, acc), do: parse_elements(rest, acc)

  defp parse_elements("(" <> rest, acc) do
    {nested, after_nested} = parse_elements(rest, [])
    parse_elements(after_nested, [nested | acc])
  end

  defp parse_elements(text, acc) do
    [token, remainder] =
      case Regex.run(~r/^([^ ()]+)(.*)$/s, text, capture: :all_but_first) do
        [token, remainder] -> [token, remainder]
      end

    parse_elements(remainder, [element(token) | acc])
  end

  defp element("b:" <> hex), do: {:bytes, Base.decode16!(hex, case: :lower)}
  defp element("s:" <> hex), do: Base.decode16!(hex, case: :lower)
  defp element("i:" <> decimal), do: String.to_integer(decimal)
  defp element("d:" <> hex), do: {:double, :binary.decode_unsigned(Base.decode16!(hex, case: :lower))}
  defp element("false"), do: false
  defp element("true"), do: true

  def corpus_lines(path) do
    path
    |> File.read!()
    |> String.split("\n", trim: true)
    |> Enum.reject(&String.starts_with?(&1, "#"))
    |> Enum.map(&String.split(&1, "\t"))
  end

  test "every corpus line holds" do
    lines = corpus_lines(@corpus)
    assert length(lines) > 1000

    for line <- lines do
      case line do
        ["pack", text, hex] ->
          tuple = parse_tuple(text)
          bytes = Base.decode16!(hex, case: :lower)
          assert Tuple.pack(tuple) == {:ok, bytes}, text
          assert Tuple.unpack(bytes) == {:ok, tuple}, hex

        ["order", lower, upper] ->
          assert Tuple.pack!(parse_tuple(lower)) < Tuple.pack!(parse_tuple(upper)), lower

        ["reject", hex, name] ->
          assert Tuple.unpack(Base.decode16!(hex, case: :lower)) == :error, name

        ["refuse", text, name] ->
          assert {:error, {:refused, _element}} = Tuple.pack(parse_tuple(text)), name
      end
    end
  end

  test "a planted wrong byte fails the comparison" do
    assert Tuple.pack(["foo", 1]) != {:ok, <<0x02, "foo", 0x00, 0x15, 0x02>>}
  end
end
