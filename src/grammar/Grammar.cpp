#include "Grammar.h"
#include "GrammarSpec.h"
#include "ProductionRule.h"

#include <queue>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

// Helper to combine multiple lambdas into one visitor
template <class... Ts> struct overloaded : Ts...
{
    using Ts::operator()...;
};

/// From a list of production rules that may be concat or variant rules,
/// generate a list of concat rules that define the same grammar.
std::vector<ProductionRuleSpec>
reduceToConcatRules(const std::vector<ProductionRuleSpec> &productionRules)
{
    std::vector<ProductionRuleSpec> concatRules;

    for (const auto &productionRule : productionRules)
    {
        if (productionRule.type == ProductionRuleType::Choice)
        {
            const auto &lhs = productionRule.symbolName;
            for (const auto &rhsVariant : productionRule.subs)
            {
                concatRules.push_back(ProductionRuleSpec{
                    .type = ProductionRuleType::Concat,
                    .symbolName = lhs,
                    .subs = {rhsVariant},
                });
            }
        }
        else if (productionRule.type == ProductionRuleType::Concat)
        {
            concatRules.push_back(productionRule);
        }
    }

    return concatRules;
}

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
        reduceToConcatRules(grammarSpec.productionRules);

    for (const auto &productionRule : reducedProductionRules)
    {
        ConsumeRuleConcat(productionRule);
    }

    // Find terminal symbols
    const auto &[terminalSymbols, unreachableSymbols] =
        FindTerminalAndUnreachableSymbols(_productionRules, _startSymbols);

    _terminalSymbols = terminalSymbols;
}

void Grammar::ConsumeRuleConcat(const ProductionRuleSpec &ruleSpec)
{
    const auto &lhs = ruleSpec.symbolName;
    const auto &rhs = ruleSpec.subs;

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

    if (ruleSpec.type != ProductionRuleType::Concat)
    {
        throw std::runtime_error(
            "Non-concat type production rule passed to ConsumeRuleConcat");
    }

    if (rhs.front() == lhs)
    {
        // Invalid for an ll gramar
        throw std::runtime_error("Left-recursion encountered");
    }

    // Should be fine.
    _productionRules[lhs].push_back(rhs);
}
