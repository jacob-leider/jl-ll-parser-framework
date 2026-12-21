#include "Grammar.h"
#include "GrammarSpec.h"
#include "ProductionRule.h"

#include <format>
#include <iostream>
#include <queue>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

std::pair<std::unordered_set<std::string>, std::unordered_set<std::string>>
FindTerminalAndUnreachableSymbols(
    const std::unordered_map<std::string, std::vector<RuleVariant>>
        &productionRules,
    const std::vector<std::string> &startSymbols)
{
    std::unordered_set<std::string> visited;
    std::queue<std::string> ruleQueue;
    for (const auto &startSymbol : startSymbols)
    {
        ruleQueue.push(startSymbol);
        visited.insert(startSymbol);
    }

    // BFS to visit everything reachable and identify terminal symbols
    std::unordered_set<std::string> terminalSymbols;
    while (!ruleQueue.empty())
    {
        const auto &curr = ruleQueue.front();
        ruleQueue.pop();

        if (!productionRules.contains(curr))
        {
            terminalSymbols.insert(curr);
            continue;
        }

        for (const auto &ruleVariant : productionRules.at(curr))
        {
            for (const auto &next : ruleVariant)
            {
                if (visited.contains(next))
                {
                    continue;
                }

                ruleQueue.push(next);
                visited.insert(next);
            }
        }
    }

    // Now we compute unreachable symbols
    std::unordered_set<std::string> unreachableSymbols;
    for (const auto &[lhs, rhs] : productionRules)
    {
        if (visited.contains(lhs))
        {
            continue;
        }

        // lhs is unreachable from the given start symbols
        unreachableSymbols.insert(lhs);

        // There may be terminal symbols on the RHS of this rule that are
        // unreachable form the given start symbols.
        for (const auto &ruleVariant : rhs)
        {
            for (const auto &sub : ruleVariant)
            {
                if (visited.contains(sub))
                {
                    continue;
                }

                unreachableSymbols.insert(sub);
            }
        }
    }

    return {terminalSymbols, unreachableSymbols};
}

Grammar::Grammar(const GrammarSpec &grammarSpec)
    : _startSymbols(grammarSpec.startSymbols)
{
    // Convert the given rules to a reduced representation where each
    // nonterminal symbol only appears in the LHS of one rule.
    const auto &reducedProductionRules =
        ReduceToConcatRules(grammarSpec.productionRules);

    for (const auto &productionRule : reducedProductionRules)
    {
        ConsumeRuleConcat(productionRule);
    }

    // Find terminal symbols
    const auto &[terminalSymbols, unreachableSymbols] =
        FindTerminalAndUnreachableSymbols(_productionRules, _startSymbols);

    _terminalSymbols = terminalSymbols;
}

void Grammar::ConsumeRuleConcat(const ProductionRule &ruleSpec)
{
    const auto &lhs = ruleSpec.SymbolName();
    const auto &rhs = ruleSpec.RHS();

    if (lhs.empty())
    {
        throw std::runtime_error("Production rule has an empty name");
    }

    if (rhs.empty())
    {
        // This is not how you define terminal symbols. Production rules must
        // have a nonemtpy RHS.
        throw std::runtime_error("RHS of production rule is empty");
    }

    if (rhs.size() > 1)
    {
        throw std::runtime_error(std::format(
            "Expected one rule variant, received {} variants", rhs.size()));
    }

    const auto &rhsVariant = rhs.front();

    if (rhsVariant.front() == lhs)
    {
        // Invalid for an ll gramar
        throw std::runtime_error("Left-recursion encountered");
    }

    // Should be fine.
    _productionRules[lhs].push_back(rhsVariant);
}
