#include "grammars.h"

GrammarSpecBNF Grammars::UTLCGrammarSpec()
{
    const GrammarSpecBNF stlcGrammarSpec{
        .startSymbols =
            {
                "term",
            },
        .productionRules =
            {
                {
                    .lhs = "term",
                    .rhs =
                        {
                            {
                                "abs",
                            },
                            {
                                "app",
                            },
                            {
                                "var",
                            },
                        },
                },
                {
                    .lhs = "abs",
                    .rhs =
                        {
                            {
                                "lambda",
                                "var",
                                "dot",
                                "term",
                            },
                        },
                },
                {
                    .lhs = "app",
                    .rhs =
                        {
                            {
                                "lparen",
                                "term",
                                "term",
                                "rparen",
                            },
                        },
                },
                {
                    .lhs = "var",
                    .rhs =
                        {
                            {
                                "name",
                            },
                        },
                },

            },
        .terminalRules =
            {
                {
                    .symbol = "name",
                    .pattern = "[a-z,A-Z]+",
                },
                {
                    .symbol = "lambda",
                    .pattern = "λ",
                },
                {
                    .symbol = "dot",
                    .pattern = "\\.",
                },
                {
                    .symbol = "lparen",
                    .pattern = "\\(",
                },
                {
                    .symbol = "rparen",
                    .pattern = "\\)",
                },

            },
    };

    return stlcGrammarSpec;
}
