#pragma once

#include <memory>
#include <optional>
#include <span>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <variant>
#include <vector>

#include "../helpers/Logger.h"
#include "../lex/Token.h"

/**
 * An evaluated production rule
 *
 * Represents an evaluated production rule of a context free grammar. Basic
 * elements are a syntax category (a label, `_cat`) and a list of subterms
 * (`_subs`).
 */
class SyntaxNode
{
  public:
    SyntaxNode(std::string cat, std::span<Token> tokens,
               std::optional<std::vector<SyntaxNode>> subs = std::nullopt);

    SyntaxNode(std::string cat, std::vector<Token> tokens,
               std::optional<std::vector<SyntaxNode>> subs = std::nullopt);

    SyntaxNode(SyntaxNode &&) = default;
    SyntaxNode(const SyntaxNode &) = default;
    SyntaxNode &operator=(SyntaxNode &&) = default;
    SyntaxNode &operator=(const SyntaxNode &) = default;
    ~SyntaxNode() = default;

    /**
     * Size in tokens
     *
     * Get the number of tokens consumed by this term.
     *
     * @return size_t Size in tokens
     */
    size_t size() const;

    bool IsTerminal() const { return !_subs.has_value(); }

    const std::string &cat() const;

    operator std::string() const;

  protected:
    /// Lefthand side of the production rule this object represents. Sometimes
    /// referred to as a syntax category. The name here is bound to change.
    /// Const because the nature of a a syntax node is dependent on the context
    /// of its syntax category.
    std::string _cat;

    /// Tokens consumed by this term.
    std::optional<std::vector<Token>> _tokens; // In case we want to own it
    std::span<const Token> _tokensSpan;

    std::optional<std::vector<SyntaxNode>> _subs;
};
