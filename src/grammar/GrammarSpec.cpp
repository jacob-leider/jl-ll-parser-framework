#include "GrammarSpec.h"
#include <cstddef>
#include <deque>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

/// Helper for GetStartSymbols (1)
std::vector<std::string>
GetStartSymbols(const std::vector<std::string> &startSymbols,
                const std::vector<ProductionRuleBNF> &rules)
{
    std::unordered_set<std::string> startSymbolsSet;
    if (!startSymbols.empty())
    {
        return startSymbols;
    }

    // If the grammar specifies no explicit start symbols, start symbol set
    // defaults to all nonterminals.
    // TODO: Make this an option
    for (const auto &rule : rules)
    {
        startSymbolsSet.insert(rule.lhs);
    }

    std::vector<std::string> out(startSymbolsSet.begin(),
                                 startSymbolsSet.end());
    return out;
}

std::vector<std::string> GetStartSymbols(const GrammarSpecBNF &grammarSpec)
{
    return GetStartSymbols(grammarSpec.startSymbols,
                           grammarSpec.productionRules);
}

// TODO: You can also do other kinds of reductions. You can reduce to a form
// where every rule is either a concatenation or an alternation of precisely two
// symbols. For this reason, I actually think the internal respresentation of
// these things for manipulating them (not just reading them during parsing)
// should be the one that I overhauled a few commits ago. The one with a
// std::vector of subexpressions and a boolean value that determined whether
// they were interpreted as a concatenation or an alternation.

std::unordered_set<std::string>
EnumerateAllSymbols(const std::vector<ProductionRuleBNF> &rules)
{
    std::unordered_set<std::string> allSymbols;
    for (const auto &rule : rules)
    {
        allSymbols.insert(rule.lhs);
        for (const auto &ruleVariant : rule.rhs)
        {
            for (const auto &symbol : ruleVariant)
            {
                allSymbols.insert(symbol);
            }
        }
    }

    return allSymbols;
}

std::pair<std::unordered_set<std::string>, std::unordered_set<std::string>>
FindTerminalAndReachableSymbols(const std::vector<std::string> &startSymbols,
                                const IndexedProductionRuleSet &indexedRules)
{
    auto startSymbolsSet =
        GetStartSymbols(startSymbols, indexedRules.productionRules);
    std::unordered_set<std::string> reachableSymbols;
    std::deque<std::string> ruleQueue(startSymbolsSet.begin(),
                                      startSymbolsSet.end());

    // BFS to visit everything reachable and identify terminal symbols
    std::unordered_set<std::string> terminalSymbols;
    while (!ruleQueue.empty())
    {
        const auto &curr = ruleQueue.front();
        ruleQueue.pop_front();

        if (!indexedRules.symbolRuleIndex.contains(curr))
        {
            terminalSymbols.insert(curr);
            continue;
        }

        auto maybeRule = indexedRules.Get(curr);
        if (!maybeRule.has_value())
        {
            // Rule is terminal.
            terminalSymbols.insert(curr);
            continue;
        }

        const auto &rule = maybeRule.value();

        for (const auto &ruleVariant : rule.rhs)
        {
            for (const auto &next : ruleVariant)
            {
                if (reachableSymbols.contains(next))
                {
                    continue;
                }

                ruleQueue.push_back(next);
                reachableSymbols.insert(next);
            }
        }
    }

    return {terminalSymbols, reachableSymbols};
}

/// Helper for FindTerminalAndUnreachableSymbols (1)
std::unordered_set<std::string>
FindAllSymbolsNotInSet(const std::vector<ProductionRuleBNF> &rules,
                       const std::unordered_set<std::string> &symbolSet)
{
    std::unordered_set<std::string> symbolsNotInSymbolSet;
    for (const auto &symbol : EnumerateAllSymbols(rules))
    {
        if (symbolSet.contains(symbol))
        {
            continue;
        }

        // lhs is unreachable from the given start symbols
        symbolsNotInSymbolSet.insert(symbol);
    }

    return symbolsNotInSymbolSet;
}

std::pair<std::unordered_set<std::string>, std::unordered_set<std::string>>
FindTerminalAndUnreachableSymbols(const std::vector<std::string> &startSymbols,
                                  const IndexedProductionRuleSet &indexedRules)
{
    auto [terminalSymbols, reachableSymbols] =
        FindTerminalAndReachableSymbols(startSymbols, indexedRules);

    // Now we compute unreachable symbols
    std::unordered_set<std::string> unreachableSymbols =
        FindAllSymbolsNotInSet(indexedRules.productionRules, reachableSymbols);

    return {terminalSymbols, unreachableSymbols};
}

/// TODO: Fix the messy design pattern here
GrammarSpec::operator GrammarSpecBNF() const
{
    return GrammarSpecBNF::FromGrammarSpec(*this);
}

void GrammarSpec::Validate()
{
    for (const auto &rule : productionRules)
    {
        ValidateProductionRule(rule.lhs, rule.rhs);
    }
};

GrammarSpecBNF GrammarSpecBNF::FromGrammarSpec(const GrammarSpec &grammarSpec)
{
    return {
        .startSymbols = grammarSpec.startSymbols,
        .productionRules = ProductionRuleSetToBNF(grammarSpec.productionRules),
        .terminalRules = grammarSpec.terminalRules,
    };
}

void GrammarSpecBNF::Validate()
{
    for (const auto &rule : productionRules)
    {
        rule.Validate();
    }
}
