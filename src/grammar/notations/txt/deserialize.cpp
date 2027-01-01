#include "deserialize.h"
#include <exception>
#include <format>
#include <optional>
#include <sstream>

namespace Txt
{

std::optional<ProductionRule> StringToProductionRule(std::istringstream &iss,
                                                     Logger &logger)
{
    std::string word;
    if (!(iss >> word))
    {
        logger.Log("(Error) Couldn't parse LHS of production rule");

        return std::nullopt;
    }

    std::string lhs = word;

    if (!(iss >> word))
    {
        logger.Log("(Error) Couldn't parse definition symbol (\"::=\")");

        return std::nullopt;
    }

    if (word != DefSymbol)
    {
        logger.Log(std::format(
            R"((Error) Expected definition symbol ("::="), recieved "{}")",
            word));

        return std::nullopt;
    }

    std::vector<std::string> rhs;
    if (!(iss >> word))
    {
        // Need at least one symbol on RHS
        logger.Log("(Error) Couldn't parse RHS of production rule");

        return std::nullopt;
    }

    rhs.push_back(word);

    // TODO: Be more careful here. Make sure we're only succeeding on eof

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

std::optional<ProductionRule> StringToProductionRule(const std::string &ruleStr,
                                                     Logger &logger)
{
    try
    {
        std::istringstream iss(ruleStr);

        return StringToProductionRule(iss, logger);
    }
    catch (std::exception &e)
    {
        // TODO: Clarify
        logger.Log("(Error) Probably from the std::istringstream constructor");

        return std::nullopt;
    }

    // This should be unreachable
    logger.Log(
        std::format("(Error) Internal error at {}:{}", __FILE__, __LINE__));

    return std::nullopt;
}

std::optional<std::vector<ProductionRule>>
StringToProductionRuleSet(const std::vector<std::string> &ruleStrs,
                          Logger &logger)
{
    std::vector<ProductionRule> rules;
    for (const auto &ruleStr : ruleStrs)
    {
        auto maybeRule = StringToProductionRule(ruleStr, logger);
        if (!maybeRule.has_value())
        {
            logger.Log(std::format(
                "(Error) Couldn't parse production rule from \"{}\"", ruleStr));

            return std::nullopt;
        }

        const auto &rule = maybeRule.value();

        rules.push_back(rule);
    }

    return rules;
}

std::optional<TerminalRule> StringToTerminalRule(std::istringstream &iss,
                                                 Logger &logger)
{
    // TODO: Replace commented-out error reporting with an error flag/message
    // out-param
    std::string word;
    if (!(iss >> word))
    {
        logger.Log("(Error) Couldn't parse LHS of terminal rule");

        return std::nullopt;
    }

    std::string lhs = word;

    if (!(iss >> word))
    {
        logger.Log("(Error) Couldn't parse definition symbol (\"::=\")");

        return std::nullopt;
    }

    if (word != DefSymbol)
    {
        logger.Log(std::format(
            R"((Error) Expected definition symbol ("::="), recieved "{}")",
            word));

        return std::nullopt;
    }

    if (!(iss >> word))
    {
        logger.Log(
            "(Error) Couldn't parse RHS of terminal rule. Expected a pattern.");

        return std::nullopt;
    }

    // TODO: Validate that the pattern is actually an EMCA compliant regex
    // pattern

    std::string rhs = word;

    return {{
        .symbol = lhs,
        .pattern = rhs,
    }};
}

std::optional<TerminalRule> StringToTerminalRule(const std::string &ruleStr,
                                                 Logger &logger)
{
    try
    {
        std::istringstream iss(ruleStr);

        return StringToTerminalRule(iss, logger);
    }
    catch (std::exception &e)
    {
        // TODO: Clarify
        logger.Log("(Error) Probably from the std::istringstream constructor");

        return std::nullopt;
    }

    // This should be unreachable
    logger.Log(
        std::format("(Error) Internal error at {}:{}", __FILE__, __LINE__));

    return std::nullopt;
}

std::optional<std::vector<TerminalRule>>
StringToTerminalRuleSet(const std::vector<std::string> &ruleStrs,
                        Logger &logger)
{
    std::vector<TerminalRule> rules;
    for (const auto &ruleStr : ruleStrs)
    {
        auto maybeRule = StringToTerminalRule(ruleStr, logger);
        if (!maybeRule.has_value())
        {
            logger.Log(std::format(
                "(Error) Couldn't parse terminal rule from \"{}\"", ruleStr));

            return std::nullopt;
        }

        const auto &rule = maybeRule.value();

        rules.push_back(rule);
    }

    return rules;
}

// TODO: Refactor to a pattern similar to the one serialization uses. But hold
// off until we decide whether or not to abandon the TxtWriter pattern.
std::optional<GrammarSpec> DeserializeGrammarSpec(const TxtPaths &txtPaths,
                                                  Logger &logger)
{
    /// 1. Extract terminals

    std::ifstream terminalsFileStream(txtPaths.terminalSymbolsPath);

    if (!terminalsFileStream.is_open())
    {
        logger.Log(std::format("(Error) Couldn't open file \"{}\" for reading",
                               txtPaths.terminalSymbolsPath.string()));

        return std::nullopt;
    }

    std::string line;
    std::vector<std::string> lines;
    while (std::getline(terminalsFileStream, line))
    {
        lines.push_back(line);
    }

    auto maybeTerminalRules = StringToTerminalRuleSet(lines, logger);

    if (!maybeTerminalRules.has_value())
    {
        logger.Log("(Error) Couldn't parse terminal rules");

        return std::nullopt;
    }

    /// 2. Extract nonterminals

    std::ifstream nonTerminalsFileStream(txtPaths.productionRulesPath);

    if (!nonTerminalsFileStream.is_open())
    {
        logger.Log(std::format("(Error) Couldn't open file \"{}\" for reading",
                               txtPaths.productionRulesPath.string()));

        return std::nullopt;
    }

    lines.clear();

    while (std::getline(nonTerminalsFileStream, line))
    {
        lines.push_back(line);
    }

    auto maybeNonTerminalRules = StringToProductionRuleSet(lines, logger);

    if (!maybeNonTerminalRules.has_value())
    {
        logger.Log("(Error) Couldn't parse production rules");

        return std::nullopt;
    }

    /// 3. Extract start symbols

    std::ifstream startFileStream(txtPaths.startPath);

    if (!startFileStream.is_open())
    {
        logger.Log(std::format("(Error) Couldn't open file \"{}\" for reading",
                               txtPaths.startPath.string()));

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
            // TODO: This is a terrible error message.
            logger.Log("(Error) Expected word");

            logger.Log("(Error) Couldn't parse start symbols");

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

std::optional<GrammarSpec> DeserializeGrammarSpec(const std::string &path,
                                                  Logger &logger)
{
    auto maybeTxtPaths = OpenTxtPaths(path, logger);

    if (!maybeTxtPaths.has_value())
    {
        logger.Log("(Error) Couldn't open txt input files");

        return std::nullopt;
    }

    const auto &txtPaths = maybeTxtPaths.value();

    return DeserializeGrammarSpec(txtPaths, logger);
}

} // namespace Txt
