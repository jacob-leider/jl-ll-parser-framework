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

/// Syntax Tree Design Pattern
///
/// Nodes in a syntax tree are `SyntaxNode`s. Terminal nodes and nonternimal
/// nodes are differentiated by the member `_data`, which is either a
/// `TerminalData` or a `NonTerminalData` instance. Non-terminal nodes reference
/// their children through `_data`, which holds a `std::vector` of
/// `std::unique_ptr`s to other `SyntaxNode`s.
///
/// Questions/TODOs
///   1. Is there any point in not making the template arguments of `_data`
///      smart pointers?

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

    static SyntaxNode FromTokens(std::span<const Token> tokens, Logger &logger);

    /**
     * Size in tokens
     *
     * Get the number of tokens consumed by this term.
     *
     * @return size_t Size in tokens
     */
    size_t size() const;

    /// Accessor for _cat
    const std::string &cat() const;

    operator std::string() const;

    bool IsTerminal() const
    {
        return !_subs.has_value();
        /*
        return std::visit(
            overloaded{
                [](const TerminalData &terminalData) { return true; },
                [](const NonTerminalData &nonTernimalData) { return false; },
            },
            _data);
        */
    }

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
