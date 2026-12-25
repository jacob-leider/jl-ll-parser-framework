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
    Parser(const GrammarSpecBNF &grammarSpec)
        : _grammar(Grammar(grammarSpec)) {};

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

    /**
     * TODO: brief
     *
     * TODO: Detail
     */
    static std::optional<SyntaxNode> ParseSymbol(std::span<Token> tokens,
                                                 const std::string &symbol,
                                                 const Grammar &grammar,
                                                 Logger &logger);

    /**
     * TODO: brief
     *
     * TODO: Detail
     */
    static std::optional<std::vector<SyntaxNode>>
    ParseVariant(std::span<Token> tokens,
                 const std::vector<std::string> &ruleVariant,
                 const Grammar &grammar, Logger &logger);

  private:
    Grammar _grammar;
};
