#pragma once

#include <memory>
#include <span>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

#include "../grammar/Grammar.h"
#include "SyntaxNode.h"

/**
 * Parser class
 *
 * In the following, "symbol" and "syntax category" are interchangable. A parser
 * needs the following inputs:
 *   1. A set of terminal symbols
 *   2. A set of production rules
 *   3. (optional) a set of start symbols. By default, this is set to all
 *      symbols.
 */
class Parser
{
  public:
    Parser(const GrammarSpec &grammarSpec) : _grammar(Grammar(grammarSpec)) {};

    Parser(Parser &&) = default;
    Parser(const Parser &) = default;
    Parser &operator=(Parser &&) = default;
    Parser &operator=(const Parser &) = default;
    ~Parser() = default;

    /**
     * Parse a sequence of tokens
     *
     * Try to parse the given sequence as each of the start symbols, in order.
     *
     * @param tokens a sequence of tokens
     * @return a Term (syntax tree)
     */
    std::optional<SyntaxNode> ParseTokenSequence(std::span<Token> tokens,
                                                 Logger &logger);

    // TODO: Do we actually want this to be public? Similar (though slightly
    // weaker) behavior can be achieved by specifying start symbols.
    std::optional<SyntaxNode> ParseTokenSequence(std::span<Token> tokens,
                                                 const std::string &cat,
                                                 Logger &logger);

  private:
    /**
     * Try to parse a sequence of tokens into a sequence of terms according to a
     * sequence of syntax categories.
     *
     * Given a sequence of tokens, try to construct a sequence of terms whose
     * syntax categories match a given sequence `ruleVariant`.
     *
     * @param tokens A sequence (`std::vector`) of tokens (`Token`)
     * @param ruleVariant A sequence (`std::vector`) of syntax categories
     * (`std::string`)
     * @return A sequence of terms (`SyntaxNode`)
     */
    std::optional<std::vector<SyntaxNode>>
    TryParseVariant(std::span<Token> tokens,
                    const std::vector<std::string> &ruleVariant,
                    Logger &logger);

    // TODO: Wrap the grammar specification members in a data class, and require
    // an instance to instantiate a `Parser`.

    Grammar _grammar;
};
