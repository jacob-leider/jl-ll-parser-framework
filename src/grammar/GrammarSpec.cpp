#include "GrammarSpec.h"
#include "ProductionRule.h"

/// From a list of production rules that may be concat or variant rules,
/// generate a list of concat rules that define the same grammar.
std::vector<ProductionRule>
ReduceToConcatRules(const std::vector<ProductionRule> &productionRules)
{
    std::vector<ProductionRule> concatRules;

    for (const auto &productionRule : productionRules)
    {

        if (productionRule.IsConcatRule())
        {
            concatRules.push_back(productionRule);
        }
        else
        {
            const auto &lhs = productionRule.SymbolName();
            for (const auto &rhsVariant : productionRule.RHS())
            {
                auto rule = ProductionRule(lhs, rhsVariant);
                concatRules.push_back(rule);
            }
        }
    }

    return concatRules;
}
