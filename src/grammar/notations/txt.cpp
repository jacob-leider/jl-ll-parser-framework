
#include "txt.h"

#include <fstream>
#include <iostream>
#include <optional>
#include <sstream>
#include <string>
#include <vector>

std::optional<ProductionRule> StringToProductionRule(const std::string &ruleStr)
{
    // TODO: Replace commented-out error reporting with an error flag/message
    // out-param
    std::istringstream iss(ruleStr);

    std::string word;
    if (!(iss >> word))
    {
        return std::nullopt;
    }

    std::string lhs = word;

    if (!(iss >> word))
    {
        return std::nullopt;
    }

    if (word != DefSymbol)
    {
        return std::nullopt;
    }

    std::vector<std::string> rhs;
    if (!(iss >> word))
    {
        // Need at least one
        return std::nullopt;
    }

    rhs.push_back(word);

    while (iss >> word)
    {
        rhs.push_back(word);
    }

    return {
        {
            .lhs = lhs,
            .rhs = rhs,
        },
    };
}

std::optional<std::vector<ProductionRule>>
StringToProductionRuleSet(const std::vector<std::string> &ruleStrs)
{
    std::vector<ProductionRule> rules;
    for (const auto &ruleStr : ruleStrs)
    {
        auto maybeRule = StringToProductionRule(ruleStr);
        if (!maybeRule.has_value())
        {
            return std::nullopt;
        }

        const auto &rule = maybeRule.value();

        rules.push_back(rule);
    }

    return rules;
}

std::optional<TerminalRule> StringToTerminalRule(const std::string &ruleStr)
{
    // TODO: Replace commented-out error reporting with an error flag/message
    // out-param
    std::istringstream iss(ruleStr);

    std::string word;
    if (!(iss >> word))
    {
        return std::nullopt;
    }

    std::string lhs = word;

    if (!(iss >> word))
    {
        return std::nullopt;
    }

    if (word != DefSymbol)
    {
        return std::nullopt;
    }

    if (!(iss >> word))
    {
        return std::nullopt;
    }

    std::string rhs = word;

    return {{
        .symbol = lhs,
        .pattern = rhs,
    }};
}

std::optional<std::vector<TerminalRule>>
StringToTerminalRuleSet(const std::vector<std::string> &ruleStrs)
{
    std::vector<TerminalRule> rules;
    for (const auto &ruleStr : ruleStrs)
    {
        auto maybeRule = StringToTerminalRule(ruleStr);
        if (!maybeRule.has_value())
        {
            return std::nullopt;
        }

        const auto &rule = maybeRule.value();

        rules.push_back(rule);
    }

    return rules;
}

std::optional<GrammarSpec>
GrammarSpecFromFiles(const std::string &startSymbolsFile,
                     const std::string &nonTerminalsFile,
                     const std::string &terminalsFile)
{
    /// Extract terminals

    std::ifstream terminalsFileStream(terminalsFile);

    if (!terminalsFileStream.is_open())
    {
        return std::nullopt;
    }

    std::string line;
    std::vector<std::string> lines;
    while (std::getline(terminalsFileStream, line))
    {
        lines.push_back(line);
    }

    auto maybeTerminalRules = StringToTerminalRuleSet(lines);

    if (!maybeTerminalRules.has_value())
    {
        return std::nullopt;
    }

    /// Extract nonterminals

    std::ifstream nonTerminalsFileStream(nonTerminalsFile);

    if (!nonTerminalsFileStream.is_open())
    {
        return std::nullopt;
    }

    lines.clear();

    while (std::getline(nonTerminalsFileStream, line))
    {
        lines.push_back(line);
    }

    auto maybeNonTerminalRules = StringToProductionRuleSet(lines);

    if (!maybeNonTerminalRules.has_value())
    {
        return std::nullopt;
    }

    /// Start symbols

    std::ifstream startFileStream(startSymbolsFile);

    if (!startFileStream.is_open())
    {
        return std::nullopt;
    }

    lines.clear();

    std::vector<std::string> startSymbols;
    while (std::getline(startFileStream, line))
    {
        std::string word;
        std::istringstream iss(line);

        if (!(iss >> word))
        {
            return std::nullopt;
        }

        // We only want the first word. Honestly, it's a problem if there are
        // multiple whitespace-separated words on a line.
        // TODO: Error out if there is another word
        startSymbols.push_back(word);
    }

    GrammarSpec spec = {
        .startSymbols = startSymbols,
        .productionRules = maybeNonTerminalRules.value(),
        .terminalRules = maybeTerminalRules.value(),
    };

    return spec;
}

std::optional<GrammarSpec> DeserializeGrammarSpec(const std::string &path)
{
    std::filesystem::path basePath = path;
    std::filesystem::path startPath = basePath / StartSymbolsFileName;
    std::filesystem::path terminalsPath = basePath / TerminalSymbolsFileName;
    std::filesystem::path nonterminalsPath =
        basePath / NonterminalSymbolsFileName;

    auto maybeSpec =
        GrammarSpecFromFiles(startPath, nonterminalsPath, terminalsPath);

    return maybeSpec;
}
