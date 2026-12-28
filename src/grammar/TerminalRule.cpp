#include "TerminalRule.h"

std::pair<std::vector<TerminalRule>, std::unordered_map<std::string, size_t>>
GroupAndIndexRules(const std::unordered_map<std::string, std::string> &ruleMap)
{
    std::vector<TerminalRule> groupedRules;
    std::unordered_map<std::string, size_t> ruleIndex;

    for (const auto &[symbol, rhs] : ruleMap)
    {
        ruleIndex[symbol] = groupedRules.size();
        groupedRules.emplace_back(symbol, rhs);
    }

    return {groupedRules, ruleIndex};
}

std::unordered_map<std::string, std::string>
BuildRuleMap(const std::vector<TerminalRule> &rules)
{
    std::unordered_map<std::string, std::string> ruleMap; // TODO: Rename
    for (const auto &rule : rules)
    {
        const auto &symbol = rule.symbol;
        const auto &pattern = rule.pattern;
        if (ruleMap.contains(symbol) && ruleMap.at(symbol) != pattern)
        {
            throw std::runtime_error(
                std::format("Terminal rule list contains two distinct "
                            "definitions for symbol {}.",
                            symbol));
        }

        ruleMap[symbol] = rule.pattern;
    }

    return ruleMap;
}

IndexedTerminalRuleSet
IndexTerminalRules(const std::vector<TerminalRule> &rules)
{
    auto ruleMap = BuildRuleMap(rules);
    auto [groupedRules, symbolRuleIndex] = GroupAndIndexRules(ruleMap);
    return {
        .symbolRuleIndex = symbolRuleIndex,
        .rules = groupedRules,
    };
}

std::optional<TerminalRule>
GetRuleFromIndex(const std::string &symbol,
                 const std::unordered_map<std::string, size_t> &symbolRuleIndex,
                 const std::vector<TerminalRule> &rules)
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

    if (rule.symbol != symbol)
    {
        throw std::runtime_error("Broken invariant: Symbol points at a "
                                 "rule for a different symbol");
    }

    return rule;
}

std::optional<TerminalRule>
IndexedTerminalRuleSet::Get(const std::string &symbol) const
{
    return GetRuleFromIndex(symbol, symbolRuleIndex, rules);
}

// Temporary :/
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

TerminalRule::operator std::string() const
{
    //
    return std::format("{} ::= {}", symbol, pattern);
}
