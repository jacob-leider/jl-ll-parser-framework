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

Parser::Parser(Grammar grammar) : _grammar(std::move(grammar)) {};

Parser::Parser(const GrammarSpecBNF &grammarSpec)
    : _grammar(Grammar(grammarSpec)) {};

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

        auto term = ParseSymbol(tokens, 0, startSymbol, _grammar, logger);

        if (!term)
        {
            logger.Log(std::format("[Top level] {} failed - parse failed",
                                   startSymbol));
            continue;
        }

        auto size = term->size();

        if (size >= tokens.size())
        {
            logger.Log(
                std::format("[Top level] {} failed - too many tokens consumed",
                            startSymbol));
            continue;
        }

        if (tokens[size].type() != "end")
        {
            logger.Log(std::format(
                "[Top level] {} failed - next token was not an 'end' token",
                startSymbol));
            continue;
        }

        return term;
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
                                              size_t pos,
                                              const std::string &symbol,
                                              const Grammar &grammar,
                                              Logger &logger)
{
    logger.LogEntry(std::format(
        "[ParseSymbol] Enter - Pos: {}, Symbol: \"{}\", Trying {} variants.",
        pos, symbol, getNumVariantsOrNA(symbol, grammar)));

    // First, try to construct it as a terminal symbol.
    if (grammar.IsTerminalSymbol(symbol))
    {
        // TODO: Rename from "first*"
        const auto &token = tokens[pos];
        const auto &tokenType = token.type();
        if (tokenType != symbol)
        {
            // TODO: Rephrase this message
            logger.LogExit(std::format(
                "[ParseSymbol] Wrong terminal symbol '{}' (raw: '{}')",
                tokenType, token.raw()));

            return std::nullopt;
        }

        logger.LogExit(std::format("[ParseSymbol] Constructed '{}' (terminal)",
                                   token.raw()));

        return SyntaxNode(symbol, tokens.subspan(pos, 1));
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

    int variantCount = 0;

    const auto &rule = maybeRule.value();
    for (const auto &ruleVariant : rule.rhs)
    {
        variantCount++;

        logger.Log(std::format("[ParseSymbol] Variant #{}", variantCount));

        auto subsOpt = ParseVariant(tokens, pos, ruleVariant, grammar, logger);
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

        auto tokensConsumed = tokens.subspan(pos, numTokensConsumed);

        logger.LogExit("[ParseSymbol] Constructed (nonterminal)");

        return SyntaxNode(symbol, tokensConsumed, std::move(subs));
    }

    logger.LogExit("[ParseSymbol] failed");

    return std::nullopt;
}

/// NOTE: All advancement of `pos` happens here
std::optional<std::vector<SyntaxNode>>
Parser::ParseVariant(std::span<Token> tokens, size_t pos,
                     const std::vector<std::string> &ruleVariant,
                     const Grammar &grammar, Logger &logger)
{
    logger.LogEntry(std::format("[TryParseVariant] Enter - Pos: {}", pos));

    std::vector<SyntaxNode> subs;
    subs.reserve(ruleVariant.size());

    for (const auto &symbol : ruleVariant)
    {
        // logger.Log(std::format("(TryParseVariant) Trying category {}", cat));

        auto subOpt = ParseSymbol(tokens, pos, symbol, grammar, logger);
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
        if (pos >= tokens.size())
        {
            throw std::runtime_error("Position out of bounds");
        }

        subs.push_back(std::move(sub));
    }

    logger.LogExit("[TryParseVariant] succeeded");

    return subs;
}
