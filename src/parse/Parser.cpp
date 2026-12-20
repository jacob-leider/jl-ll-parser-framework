#include "Parser.h"
#include "SyntaxNode.h"
#include <cstddef>
#include <format>
#include <memory>
#include <numeric>
#include <optional>
#include <stdexcept>
#include <utility>

std::optional<std::vector<std::unique_ptr<SyntaxNode>>>
Parser::TryParseVariant(std::span<Token> tokens,
                        const std::vector<std::string> &ruleVariant,
                        Logger &logger)
{
    logger.LogEntry("Enter: TryParseVariant");

    std::vector<std::unique_ptr<SyntaxNode>> out;
    out.reserve(ruleVariant.size());

    size_t pos = 0;
    for (const auto &cat : ruleVariant)
    {
        logger.Log(std::format("(TryParseVariant) Trying category {}", cat));
        auto subOpt = ParseTokenSequence(tokens.subspan(pos), cat, logger);

        if (!subOpt)
        {
            logger.LogExit("TryParseVariant failed");
            return {std::nullopt};
        }

        auto &sub = subOpt;

        if (sub->size() == 0)
        {
            // Empty expressions are problematic because they cause infinite
            // loops
            throw std::runtime_error("Parsed empty sub");
        }

        logger.Log(std::format("(TryParseVariant) sub size: {}", sub->size()));

        pos += sub->size();

        out.push_back(std::move(sub));
    }

    logger.LogExit("TryParseVariant succeeded");
    return out;
}

std::unique_ptr<SyntaxNode> Parser::ParseTokenSequence(std::span<Token> tokens,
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
        logger.Log(std::format("(Top level) Trying {}", startSymbol));

        auto term = ParseTokenSequence(tokens, startSymbol, logger);
        if (!!term)
        {
            return term;
        }

        logger.Log(std::format("(Top level) {} failed", startSymbol));
    }

    return nullptr;
}

std::unique_ptr<SyntaxNode> Parser::ParseTokenSequence(std::span<Token> tokens,
                                                       const std::string &cat,
                                                       Logger &logger)
{
    logger.LogEntry(
        std::format("Enter: ParseTokenSequence (symbol = {})", cat));

    // First, try to construct it as a terminal symbol.
    if (_grammar.TerminalSymbols().contains(cat))
    {
        if (tokens[0].type() != cat)
        {
            return nullptr;
        }

        logger.LogExit("Terminal symbol constructed");

        return std::make_unique<SyntaxNode>(SyntaxNode(
            cat,
            tokens.subspan(0, 1) /* For now these are always a single token */,
            TerminalData()));
    }

    if (!_grammar.ProductionRules().contains(cat))
    {
        // At this point we know this isn't a terminal symbol, so we have no way
        // to handle it if we don't have a production rule for it.
        throw std::runtime_error(
            std::format("Unrecognized syntax category \"{}\"", cat));
    }

    const auto &ruleVariants = _grammar.ProductionRules()[cat];

    // Now our job is to match `tokens` to `rhs` and construct a production rule
    // with the results. We try each variant in the order specified.

    for (const auto &ruleVariant : ruleVariants)
    {
        auto subsOpt = TryParseVariant(tokens, ruleVariant, logger);
        if (!subsOpt.has_value())
        {
            continue;
        }

        auto &subs = subsOpt.value();

        // Number of tokens consumed by a term is equal to the number of
        // tokens consumed by all its subterms.

        size_t numTokensConsumed = std::accumulate(
            subs.begin(), subs.end(), 0, [](size_t sum, const auto &subPtr)
            { return sum + subPtr->size(); });

        auto tokensConsumed = tokens.subspan(0, numTokensConsumed);

        logger.LogExit("Nonterminal symbol constructed");

        return std::make_unique<SyntaxNode>(
            SyntaxNode(cat, tokensConsumed, NonTerminalData(std::move(subs))));
    }

    return nullptr;
}
