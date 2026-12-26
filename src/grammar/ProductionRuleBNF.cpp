#include "ProductionRuleBNF.h"
#include "ProductionRule.h"
#include <string>
#include <vector>

static void ValidateVariant(const std::string &lhs,
                            const std::vector<std::string> &rhsVariant)
{
    if (rhsVariant.empty())
    {
        throw std::runtime_error(
            "Production rule variant is empty. I could just let the parser "
            "ignore it, but no. This ends here.");
    }

    if (rhsVariant.front() == lhs)
    {
        throw std::runtime_error(
            "Production rule is left-recursive. If the LL algorithm "
            "encounters this, it will loop indefinitely.");
    }
}

void ValidateProductionRuleBNF(const ProductionRuleBNF &productionRule)
{
    const auto &lhs = productionRule.lhs;
    const auto &rhs = productionRule.rhs;

    if (lhs.empty())
    {
        throw std::runtime_error(
            "Production rule has an empty name. Technically, there is "
            "nothing stopping me from letting you do this. Nonetheless, I "
            "choose to deprive "
            "you of this opportunity. I deem it bad form.");
    }

    if (rhs.empty())
    {
        // If you were trying to make a terminal symbol, note that terminal
        // symbols are implicit.
        throw std::runtime_error(
            "RHS of production rule is empty. If you were trying to make a "
            "terminal symbol, note that terminal symbols are implicit.");
    }

    for (const auto &rhsVariant : rhs)
    {
        ValidateVariant(lhs, rhsVariant);
    }
}

std::unordered_map<std::string, std::vector<std::vector<std::string>>>
BuildRuleMap(const std::vector<ProductionRuleBNF> &rules)
{
    std::unordered_map<std::string, std::vector<std::vector<std::string>>>
        ruleMap; // TODO: Rename
    for (const auto &rule : rules)
    {
        const auto &symbol = rule.lhs;
        for (const auto &sub : rule.rhs)
        {
            ruleMap[symbol].emplace_back(sub);
        }
    }

    return ruleMap;
}

std::pair<std::vector<ProductionRuleBNF>,
          std::unordered_map<std::string, size_t>>
GroupAndIndexRules(
    const std::unordered_map<std::string, std::vector<std::vector<std::string>>>
        &ruleMap)
{
    std::vector<ProductionRuleBNF> groupedRules;
    std::unordered_map<std::string, size_t> ruleIndex;

    for (const auto &[symbol, rhs] : ruleMap)
    {
        ruleIndex[symbol] = groupedRules.size();
        groupedRules.emplace_back(symbol, rhs);
    }

    return {groupedRules, ruleIndex};
}

std::vector<ProductionRuleBNF> RuleMapToBNFRules(
    const std::unordered_map<std::string, std::vector<std::vector<std::string>>>
        &ruleMap)
{
    std::vector<ProductionRuleBNF> bnfRules;
    bnfRules.reserve(ruleMap.size());
    for (const auto &[lhs, rhs] : ruleMap)
    {
        bnfRules.emplace_back(lhs, rhs);
    }
    return bnfRules;
}

std::vector<ProductionRuleBNF>
ProductionRuleSetToBNF(const std::vector<ProductionRule> &rules)
{
    const auto &ruleMap = BuildRuleMap(rules);
    return RuleMapToBNFRules(ruleMap);
}

IndexedProductionRuleSet
IndexProductionRules(const std::vector<ProductionRuleBNF> &rules)
{
    auto ruleMap = BuildRuleMap(rules);
    auto [groupedRules, symbolRuleIndex] = GroupAndIndexRules(ruleMap);
    return {
        .symbolRuleIndex = symbolRuleIndex,
        .productionRules = groupedRules,
    };
}

IndexedProductionRuleSet
IndexProductionRules(const std::vector<ProductionRule> &rules)
{
    auto ruleMap = BuildRuleMap(rules);
    auto [groupedRules, symbolRuleIndex] = GroupAndIndexRules(ruleMap);
    return {
        .symbolRuleIndex = symbolRuleIndex,
        .productionRules = groupedRules,
    };
}

std::optional<ProductionRuleBNF>
GetRuleFromIndex(const std::string &symbol,
                 const std::unordered_map<std::string, size_t> &symbolRuleIndex,
                 const std::vector<ProductionRuleBNF> &rules)
{
    if (!symbolRuleIndex.contains(symbol))
    {
        return std::nullopt;
    }

    auto index = symbolRuleIndex.at(symbol);

    if (index >= rules.size())
    {
        throw std::runtime_error(
            "Broken invariant: Index of symbol rule is out of bounds");
    }

    const auto &rule = rules[index];

    if (rule.lhs != symbol)
    {
        throw std::runtime_error("Broken invariant: Symbol points at a "
                                 "rule for a different symbol");
    }

    return rule;
}

std::optional<ProductionRuleBNF>
IndexedProductionRuleSet::Get(const std::string &symbol) const
{
    return GetRuleFromIndex(symbol, symbolRuleIndex, productionRules);
}
