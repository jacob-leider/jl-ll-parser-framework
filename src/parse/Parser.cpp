#include "Parser.h"
#include "SyntaxNode.h"
#include <cstddef>
#include <format>
#include <getopt.h>
#include <numeric>
#include <optional>
#include <stdexcept>
#include <string>
#include <utility>

// TODO: Keep track of position for logging purposes

std::optional<SyntaxNode> Parser::ParseTokenSequence(std::span<Token> tokens,
                                                     Logger &logger)
{
    // TODO: If starters are specified, try those. Otherwise, try everything.
    if (_grammar.StartSymbols().empty())
    {
        throw std::runtime_error(
            "Default behavior for start symbols not yet implemented");
    }

    for (const auto &startSymbol : _grammar.StartSymbols())
    {
        logger.Log(
            std::format("[Top level] Trying start symbol \"{}\"", startSymbol));

        auto term = ParseSymbol(tokens, startSymbol, _grammar, logger);
        if (!!term)
        {
            return term;
        }

        logger.Log(std::format("[Top level] {} failed", startSymbol));
    }

    return std::nullopt;
}

/// Logging helper: Determine the number of rule variants for this symbol in the
/// grammar, or N / A if the symbol is Unrecognized or terminal.
std::string getNumVariantsOrNA(const std::string &symbol,
                               const Grammar &grammar)
{
    if (grammar.TerminalSymbols().contains(symbol))
    {
        return "N / A";
    }

    auto maybeRule = grammar.ProductionRuleFor(symbol);

    if (!maybeRule.has_value())
    {
        // This is actually an error, but catching it is not our job. Caller
        // will hopefully throw later.
        return "N / A";
    }

    const auto &rule = maybeRule.value();

    return std::to_string(rule.rhs.size());
}

/// Try to parse a symbol from a token sequence given a grammar.
std::optional<SyntaxNode> Parser::ParseSymbol(std::span<Token> tokens,
                                              const std::string &symbol,
                                              const Grammar &grammar,
                                              Logger &logger)
{
    logger.LogEntry(
        std::format("[ParseSymbol] Enter - Symbol: \"{}\". Trying {} variants.",
                    symbol, getNumVariantsOrNA(symbol, grammar)));

    // First, try to construct it as a terminal symbol.
    if (grammar.IsTerminalSymbol(symbol))
    {
        const auto &firstToken = tokens[0];
        const auto &firstTokenType = firstToken.type();
        if (firstTokenType != symbol)
        {
            // TODO: Rephrase this message
            logger.LogExit("[ParseSymbol] Wrong terminal symbol");
            return std::nullopt;
        }

        logger.LogExit("[ParseSymbol] Constructed (terminal)");

        return SyntaxNode(
            symbol,
            tokens.subspan(0, 1) /* For now these are always a single token */);
    }

    // Not a terminal symbol. Try it as a nonterminal symbol.

    auto maybeRule = grammar.ProductionRuleFor(symbol);

    if (!maybeRule.has_value())
    {
        // Not a terminal symbol, not a nonterminal symbol. That's an error.
        throw std::runtime_error(
            std::format("Unrecognized syntax category \"{}\"", symbol));
    }

    // Now our job is to match `tokens` to `rhs` and construct a production rule
    // with the results. We try each variant in the order specified.

    const auto &rule = maybeRule.value();
    for (const auto &ruleVariant : rule.rhs)
    {
        auto subsOpt = ParseVariant(tokens, ruleVariant, grammar, logger);
        if (!subsOpt.has_value())
        {
            continue;
        }

        auto &subs = subsOpt.value();

        // Number of tokens consumed by a term is equal to the number of
        // tokens consumed by all its subterms.

        size_t numTokensConsumed = std::accumulate(
            subs.begin(), subs.end(), 0,
            [](size_t sum, const auto &sub) { return sum + sub.size(); });

        auto tokensConsumed = tokens.subspan(0, numTokensConsumed);

        logger.LogExit("[ParseSymbol] Constructed (nonterminal)");

        return SyntaxNode(symbol, tokensConsumed, std::move(subs));
    }

    logger.LogExit("[ParseSymbol] failed");

    return std::nullopt;
}

std::optional<std::vector<SyntaxNode>>
Parser::ParseVariant(std::span<Token> tokens,
                     const std::vector<std::string> &ruleVariant,
                     const Grammar &grammar, Logger &logger)
{
    logger.LogEntry("[TryParseVariant] Enter");

    std::vector<SyntaxNode> subs;
    subs.reserve(ruleVariant.size());

    size_t pos = 0;
    for (const auto &cat : ruleVariant)
    {
        // logger.Log(std::format("(TryParseVariant) Trying category {}", cat));

        auto subOpt = ParseSymbol(tokens.subspan(pos), cat, grammar, logger);
        if (!subOpt.has_value())
        {
            logger.LogExit("[TryParseVariant] failed");

            return {std::nullopt};
        }

        auto &sub = subOpt.value();
        if (sub.size() == 0)
        {
            // Empty expressions are problematic because they cause infinite
            // loops
            throw std::runtime_error("Parsed empty sub");
        }

        pos += sub.size();
        subs.push_back(std::move(sub));
    }

    logger.LogExit("[TryParseVariant] succeeded");

    return subs;
}
