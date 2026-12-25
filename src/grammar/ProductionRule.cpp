#include "ProductionRule.h"
#include <vector>

ProductionRuleIR::ProductionRuleIR(std::string symbolName,
                                   std::vector<std::string> rhs, bool isConcat)
    : _isConcat(isConcat), _symbolName(std::move(symbolName)),
      _rhs(std::move(rhs))
{
}

std::unordered_map<std::string, std::vector<std::vector<std::string>>>
BuildRuleMap(const std::vector<ProductionRule> &rules)
{
    std::unordered_map<std::string, std::vector<std::vector<std::string>>>
        ruleMap; // TODO: Rename
    for (const auto &rule : rules)
    {
        ruleMap[rule.lhs].emplace_back(rule.rhs);
    }

    return ruleMap;
}
