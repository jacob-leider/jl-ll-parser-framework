#pragma once

#include "ProductionRule.h"
#include "ProductionRuleBNF.h"
#include "TerminalRule.h"
#include <format>
#include <initializer_list>
#include <iostream>
#include <optional>
#include <stdexcept>
#include <string>
#include <unordered_set>
#include <utility>
#include <vector>

struct GrammarSpecBNF;

/// Minimal info needed to define a grammar: Start symbols and production rules.
/// `terminalSymbolDefinitions` can be thought of as a kind of production rule.
struct GrammarSpec
{
    std::vector<std::string> startSymbols;
    std::vector<ProductionRule> productionRules;
    std::vector<TerminalRule> terminalRules;

    operator GrammarSpecBNF() const;

    void Validate()
    {
        for (const auto &rule : productionRules)
        {
            ValidateProductionRule(rule.lhs, rule.rhs);
        }
    }
};

/// Minimal info needed to define a grammar: Start symbols and production
/// rules. `terminalSymbolDefinitions` can be thought of as a kind of
/// production rule.
struct GrammarSpecBNF
{
    std::vector<std::string> startSymbols;
    std::vector<ProductionRuleBNF> productionRules;
    std::vector<TerminalRule> terminalRules;

    static GrammarSpecBNF FromGrammarSpec(const GrammarSpec &grammarSpec);

    void Validate()
    {
        for (const auto &rule : productionRules)
        {
            for (const auto &variant : rule.rhs)
            {
                ValidateProductionRule(rule.lhs, variant);
            }
        }
    }
};

/// Compute the set of starting symbols for a `GrammarSpec`. If a
/// `grammarSpec.startSymbols` is nonempty, it will be returned. Otherwise,
/// a set of all nonterminal symbols will be returned.
std::vector<std::string> GetStartSymbols(const GrammarSpecBNF &grammarSpec);

/// Enumerate every symbol, terminal and nonterminal, appearing in any of
/// the variants of any of the production rules in `rules`.
std::unordered_set<std::string>
EnumerateAllSymbols(const std::vector<ProductionRuleBNF> &rules);

/// Determine every symbol _reachable_ from the given (or default) start
/// symbols via the given (indexed) set of production rules, and the set of
/// terminal symbols.
std::pair<std::unordered_set<std::string>, std::unordered_set<std::string>>
FindTerminalAndReachableSymbols(const std::vector<std::string> &startSymbols,
                                const IndexedProductionRuleSet &indexedRules);

/// Determine every symbol _unreachable_ from the given (or default) start
/// symbols via the given (indexed) set of production rules, and the set of
/// terminal symbols.
std::pair<std::unordered_set<std::string>, std::unordered_set<std::string>>
FindTerminalAndUnreachableSymbols(const std::vector<std::string> &startSymbols,
                                  const IndexedProductionRuleSet &indexedRules);
