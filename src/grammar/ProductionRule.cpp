#include "ProductionRule.h"
#include <format>
#include <string>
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

void ValidateProductionRule(const std::string &lhs,
                            const std::vector<std::string> &rhs)
{
    if (rhs.empty())
    {
        throw std::runtime_error(
            "Production rule variant is empty. I could just let the parser "
            "ignore it, but no. This ends here.");
    }

    if (rhs.front() == lhs)
    {
        throw std::runtime_error(
            "Production rule is left-recursive. If the LL algorithm "
            "encounters this, it will loop indefinitely.");
    }
}

void ProductionRule::Validate() const { ValidateProductionRule(lhs, rhs); }

/// Helper for `ProductionRule::operator std::string()`
/// TODO: Create a single header for all of this string manipulation crap.
static std::string join(const std::vector<std::string> &vec,
                        std::string_view delim)
{
    if (vec.empty())
    {
        return "";
    }

    // Calculate total size to avoid multiple reallocations
    size_t total_size = delim.size() * (vec.size() - 1);
    for (const auto &elem : vec)
    {
        total_size += elem.size();
    }

    std::string result;
    result.reserve(total_size);

    result += vec[0];
    for (size_t i = 1; i < vec.size(); ++i)
    {
        result += delim;
        result += vec[i];
    }

    return result;
}

ProductionRule::operator std::string() const
{
    return std::format("{} ::= {}", lhs, join(rhs, " "));
}
