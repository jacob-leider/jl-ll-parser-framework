#include "grammars.h"

GrammarSpec Grammars::STLCGrammarSpec()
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
                            "colon",
                            "type",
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
                {
                    .type = ProductionRuleType::Concat,
                    .symbolName = "type",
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
                {
                    .pattern = ":",
                    .name = "colon",
                },
            },
    };

    return stlcGrammarSpec;
}
