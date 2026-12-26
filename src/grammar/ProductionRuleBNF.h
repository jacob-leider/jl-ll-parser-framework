#pragma once

#include "ProductionRule.h"
#include <string>
#include <unordered_map>
#include <vector>

struct ProductionRuleBNF
{
    std::string lhs;
    std::vector<std::vector<std::string>> rhs;

    void Validate() const;
};

/// Wrapper for a `std::vector` of `ProductionRule`s indexed by LHS.
struct IndexedProductionRuleSet
{
    std::unordered_map<std::string, size_t> symbolRuleIndex; // TODO: Rename
    std::vector<ProductionRuleBNF> productionRules;
    [[nodiscard]] std::optional<ProductionRuleBNF>
    Get(const std::string &symbolName) const;
};

/// Helper for IndexProductionRules
std::unordered_map<std::string, std::vector<std::vector<std::string>>>
BuildRuleMap(const std::vector<ProductionRuleBNF> &rules);

/// Helper for IndexProductionRules
/// TODO: This could probably be made generic
std::pair<std::vector<ProductionRuleBNF>,
          std::unordered_map<std::string, size_t>>
GroupAndIndexRules(
    const std::unordered_map<std::string, std::vector<std::vector<std::string>>>
        &ruleMap);

std::vector<ProductionRuleBNF> RuleMapToBNFRules(
    const std::unordered_map<std::string, std::vector<std::vector<std::string>>>
        &ruleMap);

std::vector<ProductionRuleBNF>
ProductionRuleSetToBNF(const std::vector<ProductionRule> &rules);

/// Group BNF-form production rules by LHS and create a map from symbol names to
/// indices of the corresponding grouped rules.
IndexedProductionRuleSet
IndexProductionRules(const std::vector<ProductionRuleBNF> &rules);

/// Group production rules by LHS and create a map from symbol names to indices
/// of the corresponding grouped rules.
IndexedProductionRuleSet
IndexProductionRules(const std::vector<ProductionRule> &rules);
