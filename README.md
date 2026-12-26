# JL LL Parser Framework

<!--toc:start-->
- [JL LL Parser Framework](#jl-ll-parser-framework)
  - [Grammar Spec](#grammar-spec)
<!--toc:end-->

A framework for generating parsers for LL(k) grammars. I define an LL(k) grammar
as a context free grammar (CFG) in which the lefthand side (LHS) of every
production rule is a single nonterminal symbol, and the first term of every
variant of the righthand side (RHS) of every production rule is distinct from
the LHS. The first condition enforces that the grammar is context-free, and the
second condition ensures the absence of left-recursion.

## Grammar Spec

To define an LL(k) grammar that this framework will generate a parser for, you
must define terminal symbols and production rules (nonterminal symbols are
inferred from the production rule definitions).
