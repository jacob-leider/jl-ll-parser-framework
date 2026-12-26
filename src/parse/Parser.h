#pragma once

#include <optional>
#include <span>
#include <string>
#include <vector>

#include "../grammar/Grammar.h"
#include "../grammar/GrammarSpec.h"
#include "../helpers/Logger.h"
#include "SyntaxNode.h"

/// Parser class
///
/// In the following, "symbol" and "syntax category" are interchangable. A
/// parser needs the following inputs:
///   1. A set of terminal symbols
///   2. A set of production rules
///   3. (optional) a set of start symbols. By default, this is set to all
///      symbols.
class Parser
{
  public:
    Parser(Grammar grammar);
    Parser(const GrammarSpecBNF &grammarSpec);

    Parser(Parser &&) = default;
    Parser(const Parser &) = default;
    Parser &operator=(Parser &&) = default;
    Parser &operator=(const Parser &) = default;
    ~Parser() = default;

    /// Try to parse the given sequence. Tries each start symbol, in order.
    std::optional<SyntaxNode> ParseTokenSequence(std::span<Token> tokens,
                                                 Logger &logger);

    static std::optional<SyntaxNode>
    ParseSymbol(std::span<Token> tokens, size_t pos, const std::string &symbol,
                const Grammar &grammar, Logger &logger);

    static std::optional<std::vector<SyntaxNode>>
    ParseVariant(std::span<Token> tokens, size_t pos,
                 const std::vector<std::string> &ruleVariant,
                 const Grammar &grammar, Logger &logger);

  private:
    Grammar _grammar;
};
