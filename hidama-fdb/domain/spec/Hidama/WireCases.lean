import Hidama.Tuple
/-!
# hidama — the golden exchanges of the logic API over HTTP/3, version 1

The requests and responses of `docs/design/ecto-wire-v1.md`, as tuples. `lake exe wire-corpus` packs
them into `corpus/wire-v1.txt`. The answers are written here by hand, because the microKanren kernel
(V-Sekai-fire/hidama-netphysd#57) is not specified yet; #57 takes them over and computes them.
Versions are a fresh store's: 0 after a reset, one more per commit.
-/
namespace Hidama.WireCases

open Hidama.TupleCodec

def text (value : String) : Element := .string value
def int (value : Int) : Element := .integer value
def tuple (elements : List Element) : Element := .nested elements

/-! ## Terms -/

def atom (element : Element) : Element := tuple [int 0, element]
def var (level : Nat) : Element := tuple [int 1, int level]
def pair (car cdr : Element) : Element := tuple [int 2, car, cdr]
def number (value : Int) : Element := atom (int value)

/-! ## Goals -/

def unify (left right : Element) : Element := tuple [text "==", left, right]
def fresh (count : Nat) (goal : Element) : Element := tuple [text "fresh", int count, goal]
def conj (goals : List Element) : Element := tuple (text "conj" :: goals)
def disj (goals : List Element) : Element := tuple (text "disj" :: goals)
def relation (id : Int) (keys values : List Element) : Element :=
  tuple [text "relation", int id, tuple keys, tuple values]
def negation (goal : Element) : Element := tuple [text "not", goal]
def compare (operator : String) (left right : Element) : Element :=
  tuple [text "compare", text operator, left, right]

/-! ## Requests -/

def query (space variables : Nat) (goal : Element) (projection : List Element)
    (options : List Element) : List Element :=
  [text "query", int 1, int space, int variables, goal, tuple projection, tuple options]

def option (name : String) (value : Int) : Element := tuple [text name, int value]

def resume (continuation : Element) : List Element := [text "resume", int 1, continuation]

def commit (space variables : Nat) (options checks operations : List Element) : List Element :=
  [text "commit", int 1, int space, int variables, tuple options, tuple checks, tuple operations]

def check (kind : String) (goal : Element) : Element := tuple [text kind, goal]
def assert (id : Int) (keys values : List Element) : Element :=
  tuple [text "assert", int id, tuple keys, tuple values]
def retract (id : Int) (keys : List Element) : Element := tuple [text "retract", int id, tuple keys]
def retractPrefix (id : Int) (keyPrefix : List Element) : Element :=
  tuple [text "retract_prefix", int id, tuple keyPrefix]
def allocate (level : Nat) (id : Int) : Element := tuple [text "allocate", int level, int id]

/-! ## Responses -/

def answers (rows : List (List Element)) : List Element := [text "answers", tuple (rows.map tuple)]
def more (continuation : Element) : List Element := [text "more", continuation]
def done (readVersion : Nat) : List Element := [text "done", int readVersion]
def committed (version : Nat) (allocated : List Element) : List Element :=
  [text "committed", int version, tuple allocated]
def error (code : String) (detail : List Element) : List Element := [text "error", text code, tuple detail]

/-! ## The exchanges -/

inductive Step where
  | reset (name : String)
  | exchange (name : String) (request : List Element) (responses : List (List Element))
  /-- A request frame whose payload is these raw bytes, not a packed request. -/
  | raw (name : String) (payload : List UInt8) (responses : List (List Element))

def space : Nat := 7
def greeting : Int := 1

def column (name : String) (family : TypeFamily) : Element := tuple [text name, int family.code]

def greetingSchema : Element :=
  assert 0 [number greeting, number 0]
    [atom (text "greeting"), atom (tuple [column "id" .integer]), atom (tuple [column "count" .integer])]

def scan : Element := relation greeting [var 0] [var 1]

def scanQuery (options : List Element) : List Element := query space 2 scan [var 0, var 1] options

def steps : List Step := [
  .reset "a fresh store holds only the root schema row",
  .exchange "a schema row catalogues relation 1, greeting: key id integer, value count integer"
    (commit space 0 [] [] [greetingSchema]) [committed 1 []],
  .exchange "two rows in one commit"
    (commit space 0 [] [] [assert greeting [number 1] [number 42], assert greeting [number 2] [number 7]])
    [committed 2 []],
  .exchange "a relation goal with free keys reads the relation in key order"
    (scanQuery []) [answers [[number 1, number 42], [number 2, number 7]], done 2],
  .exchange "a bound key is a point read"
    (query space 1 (relation greeting [number 1] [var 0]) [var 0] []) [answers [[number 42]], done 2],
  .exchange "a full page ends with more and a continuation"
    (scanQuery [option "limit" 1])
    [answers [[number 1, number 42]], more (tuple [tuple (scanQuery [option "limit" 1]), int 2, int 1])],
  .exchange "resume skips the answers already sent, at the first page's read version"
    (resume (tuple [tuple (scanQuery [option "limit" 1]), int 2, int 1]))
    [answers [[number 2, number 7]], done 2],
  .exchange "disj interleaves: the relation goal suspends, so the unification answers first"
    (query space 1 (disj [relation greeting [var 0] [number 42], unify (var 0) (number 5)]) [var 0] [])
    [answers [[number 5], [number 1]], done 2],
  .exchange "conj joins a relation goal with a comparison of ground atoms"
    (query space 2 (conj [scan, compare ">" (var 1) (number 10)]) [var 0, var 1] [])
    [answers [[number 1, number 42]], done 2],
  .exchange "not succeeds when its goal has no answer"
    (query space 2 (conj [scan, negation (unify (var 1) (number 42))]) [var 0, var 1] [])
    [answers [[number 2, number 7]], done 2],
  .exchange "fresh binds the next level; a pair and an unbound variable reify"
    (query space 2 (fresh 1 (conj [unify (var 2) (atom (text "x")), unify (var 0) (pair (var 2) (var 1))]))
      [var 0] [])
    [answers [[pair (atom (text "x")) (var 0)]], done 2],
  .exchange "no fuel: the first suspension cannot be forced"
    (scanQuery [option "fuel" 0]) [error "fuel_exhausted" []],
  .exchange "a relation with no schema row"
    (query space 1 (relation 9 [var 0] []) [var 0] []) [error "unknown_relation" [int 9]],
  .exchange "a comparison of an unbound variable"
    (query space 2 (compare "<" (var 0) (var 1)) [] []) [error "instantiation" []],
  .exchange "a variable outside its scope"
    (query space 1 (unify (var 1) (number 1)) [var 0] []) [error "malformed" []],
  .raw "a frame that does not unpack" [0x02, 0x71] [error "malformed" []],
  .exchange "a tuple that is not a request" [text "query"] [error "malformed" []],
  .exchange "a version the server does not speak" [text "query", int 2] [error "unsupported_version" [int 1]],
  .exchange "subscribe is reserved" [text "subscribe", int 1] [error "unsupported" [text "subscribe"]],
  .exchange "a goal the server does not have"
    (query space 0 (tuple [text "aggregate"]) [] []) [error "unsupported" [text "aggregate"]],
  .exchange "a none check with an answer fails, and the commit writes nothing"
    (commit space 0 [] [check "none" (fresh 1 (relation greeting [number 1] [var 0]))]
      [assert greeting [number 1] [number 0]])
    [error "check_failed" [int 0]],
  .exchange "a some check with an answer passes"
    (commit space 0 [] [check "some" (fresh 1 (relation greeting [number 1] [var 0]))]
      [assert greeting [number 1] [number 43]])
    [committed 3 []],
  .exchange "a read-conflict range written after the read version is a conflict"
    (commit space 0 [option "read_version" 2] [check "reads" (fresh 1 (relation greeting [number 1] [var 0]))]
      [assert greeting [number 2] [number 8]])
    [error "conflict" []],
  .exchange "allocate binds one more than the largest key"
    (commit space 1 [] [] [allocate 0 greeting, assert greeting [var 0] [number 5]]) [committed 4 [int 3]],
  .exchange "a query reads at an older read version"
    (scanQuery [option "read_version" 2]) [answers [[number 1, number 42], [number 2, number 7]], done 2],
  .exchange "the latest version holds the later writes"
    (scanQuery []) [answers [[number 1, number 43], [number 2, number 7], [number 3, number 5]], done 4],
  .exchange "retract clears one row" (commit space 0 [] [] [retract greeting [number 3]]) [committed 5 []],
  .exchange "a row that does not fit the layout"
    (commit space 0 [] [] [assert greeting [atom (text "x")] [number 1]]) [error "nonconforming" [int 1]],
  .exchange "a new version that changes the key columns"
    (commit space 0 [] []
      [assert 0 [number greeting, number 1]
        [atom (text "greeting"), atom (tuple [column "id" .string]), atom (tuple [column "count" .integer])]])
    [error "catalog_refused" [int 1, int 1]],
  .exchange "a schema row cannot be retracted"
    (commit space 0 [] [] [retract 0 [number greeting, number 0]]) [error "catalog_refused" [int 1, int 0]],
  .exchange "an operation term that is not ground"
    (commit space 1 [] [] [assert greeting [var 0] [number 1]]) [error "instantiation" []],
  .exchange "retract_prefix with an empty prefix clears the relation"
    (commit space 0 [] [] [retractPrefix greeting []]) [committed 6 []],
  .exchange "an empty relation: no answers frame, only done" (scanQuery []) [done 6]
]

end Hidama.WireCases
