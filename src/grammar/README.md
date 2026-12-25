# Grammar Model

While the `GrammarSpec` and `Grammar` classes carry definitions for tokens and nonterminal symbols, lexical tokenization and parsing are separate phases with no insight into each other. The same grammar object is passed to both a lexer and parser.
