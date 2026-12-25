#include "grammars.h"

GrammarSpecBNF Grammars::STLCGrammarSpec()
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
                {
                    .lhs = "type",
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
            },
    };

    return stlcGrammarSpec;
}
