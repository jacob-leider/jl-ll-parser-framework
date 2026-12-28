#pragma once

/// Helper for IndexTerminalRules (2)
#include <format>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

/// Minimal info needed to define a "terminal" symbol. "Terminal" is in quotes
/// because these are defined by regexs, so they are not really terminal symbols
/// by the standard definition.
struct TerminalRule
{
    std::string symbol;
    std::string pattern;

    operator std::string() const;
};

struct IndexedTerminalRuleSet
{
    std::unordered_map<std::string, size_t> symbolRuleIndex; // TODO: Rename
    std::vector<TerminalRule> rules;

    [[nodiscard]] std::optional<TerminalRule>
    Get(const std::string &symbolName) const;
};

std::pair<std::vector<TerminalRule>, std::unordered_map<std::string, size_t>>
GroupAndIndexRules(const std::unordered_map<std::string, std::string> &ruleMap);

/// Helper for IndexTerminalRules
std::unordered_map<std::string, std::string>
BuildRuleMap(const std::vector<TerminalRule> &rules);

IndexedTerminalRuleSet
IndexTerminalRules(const std::vector<TerminalRule> &rules);
