#include "grammars.h"

GrammarSpecBNF Grammars::STLCGrammarSpec()
{
    GrammarSpecBNF stlcGrammarSpec{
        .startSymbols =
            {
                // Two strata: Types and terms.
                "type",
                "term",
            },
        .productionRules =
            {
                // TYPE-LEVEL
                {
                    .lhs = "type",
                    .rhs =
                        {
                            {
                                // Need to wrap with '(' ')' to
                                // prevent left-recursion
                                "functiontype",
                            },
                            {
                                "name",
                            },

                        },
                },
                {
                    .lhs = "functiontype",
                    .rhs =
                        {
                            {
                                "lparen",
                                "type",
                                "arrow",
                                "type",
                                "rparen",
                            },
                        },
                },
                // TERM-LEVEL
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
                                "colon",
                                "type",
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
                {
                    .symbol = "colon",
                    .pattern = ":",
                },
                {
                    .symbol = "arrow",
                    .pattern = "→",
                },
            },
    };

    return stlcGrammarSpec;
}
