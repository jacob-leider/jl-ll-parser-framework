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
                ProductionRule("term",
                               ProductionRuleRHS{
                                   {"abs"},
                                   {"app"},
                                   {"var"},
                               }),
                ProductionRule("abs",
                               {
                                   "lambda",
                                   "var",
                                   "colon",
                                   "type",
                                   "dot",
                                   "term",
                               }),
                ProductionRule("app",
                               {
                                   "lparen",
                                   "term",
                                   "term",
                                   "rparen",
                               }),
                ProductionRule("var",
                               {
                                   "name",
                               }),
                ProductionRule("type",
                               {
                                   "name",
                               }),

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
