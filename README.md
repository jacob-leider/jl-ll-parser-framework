# JL LL Parser Framework

<!--toc:start-->
- [JL LL Parser Framework](#jl-ll-parser-framework)
  - [Defining a Grammar](#defining-a-grammar)
    - [Tokens](#tokens)
    - [Production Rules](#production-rules)
  - [Grammar Definition Formats](#grammar-definition-formats)
    - [TXT Format](#txt-format)
<!--toc:end-->

A framework for generating parsers for LL(k) grammars. I define an LL(k) grammar
as a context free grammar (CFG) in which the lefthand side (LHS) of every
production rule is a single nonterminal symbol, and the first term of every
variant of the righthand side (RHS) of every production rule is distinct from
the LHS. The first condition enforces that the grammar is context-free, and the
second condition ensures the absence of left-recursion.

## Defining a Grammar

There are three steps to defining a grammar: Defining a set of tokens, defining
a set of production rules which operate on tokens (and treat tokens as terminal
symbols), and defining a set of start symbols.

### Tokens

Tokens are chunks of text that are defined using regular expressions. Note that
from a mathematical perspective, this means token definitions are really just
shorthand for more production rules.

Important note: If two of your terminal symbols' patterns collide, none of the grammar
functionality I provide will catch that. It is (at the moment) on you to verify
ahead of time that your token definitions are pairwise disjoint.

### Production Rules

Production rules are strings of the form

```
symbol ::= symbol symbol*
```

A production rule `a ::= b c d` specifies that a nonterminal symbol `a` can be
constructed by concatenating nonterminal symbols `b`, `c` and `d`.

Start symbols are a set of symbols that are allowed to root a syntax tree. For
example, if our grammar consists solely of the production rule `a ::= b c` and
our set of start symbols consists of `a` and `b`, then the only syntax trees a
parser for this grammar will generate will be rooted at `a` or `b`.

## Grammar Definition Formats

This framework provides a few ways to serialize a grammar.

### TXT Format

TXT format is the first format I came up with, and aimed to be the simplest. A
grammar definition in TXT format consists of a directory with three files:
`start.txt`, `terminals.txt` and `nonterminals.txt`. `start.txt` contains a
newline-delimited list of symbol names which specify the start symbols.
`nonterminals.txt` specify a newline-delimited list of production rules. The
format of each production rule is

```
symbol ::= symbol symbol*
```

`terminals.txt` is a newline-delimited list of "terminal symbol definitions" or
"terminal definitions" (note that these are terms I made up--Completely non-
standard in formal language theory) which are given as

```
symbol ::= pattern
```

Here, `pattern` is a regular expression using the ECMAScript (JavaScript)
regular expression grammar.
