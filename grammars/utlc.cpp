#include "grammars.h"

GrammarSpec Grammars::UTLCGrammarSpec()
{
    const GrammarSpec stlcGrammarSpec{
        .startSymbols =
            {
                "term",
            },
        .productionRules =
            {
                {
                    .type = ProductionRuleType::Choice,
                    .symbolName = "term",
                    .subs =
                        {
                            "abs",
                            "app",
                            "var",
                        },
                },
                {
                    .type = ProductionRuleType::Concat,
                    .symbolName = "abs",
                    .subs =
                        {
                            "lambda",
                            "var",
                            "dot",
                            "term",
                        },
                },
                {
                    .type = ProductionRuleType::Concat,
                    .symbolName = "app",
                    .subs =
                        {
                            "lparen",
                            "term",
                            "term",
                            "rparen",
                        },
                },
                {
                    .type = ProductionRuleType::Concat,
                    .symbolName = "var",
                    .subs =
                        {
                            "name",
                        },
                },
            },
        .terminalSymbolDefinitions =
            {
                {
                    .pattern = "[a-z,A-Z]+",
                    .name = "name",
                },
                {
                    .pattern = "λ",
                    .name = "lambda",
                },
                {
                    .pattern = "\\.",
                    .name = "dot",
                },
                {
                    .pattern = "\\(",
                    .name = "lparen",
                },
                {
                    .pattern = "\\)",
                    .name = "rparen",
                },
            },
    };

    return stlcGrammarSpec;
}
