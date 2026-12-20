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

// Helper to combine multiple lambdas into one visitor
template <class... Ts> struct overloaded : Ts...
{
    using Ts::operator()...;
};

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

class SyntaxNode;

/// Empty for now
class TerminalData
{
  public:
    TerminalData() = default;
    TerminalData(TerminalData &&) = default;
    TerminalData(const TerminalData &) = default;
    TerminalData &operator=(TerminalData &&) = default;
    TerminalData &operator=(const TerminalData &) = default;
    ~TerminalData() = default;

    operator std::string() const;

  private:
};

class NonTerminalData
{
  public:
    NonTerminalData(std::vector<std::unique_ptr<SyntaxNode>> subs)
        : _subs(std::move(subs))
    {
    }
    NonTerminalData(NonTerminalData &&) = default;
    NonTerminalData(const NonTerminalData &) = default;
    NonTerminalData &operator=(NonTerminalData &&) = default;
    NonTerminalData &operator=(const NonTerminalData &) = default;
    ~NonTerminalData() = default;

    operator std::string() const;

  private:
    /// The sequence of terms on the righthand side of a production rule. Not
    /// set for terminal symbols.
    std::vector<std::unique_ptr<SyntaxNode>> _subs;
};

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
    SyntaxNode(const std::string &cat, std::span<Token> tokens,
               NonTerminalData nonTernimalData);
    SyntaxNode(const std::string &cat, std::span<Token> tokens,
               TerminalData terminalData);
    SyntaxNode(SyntaxNode &&) = default;
    SyntaxNode(const SyntaxNode &) = default;
    SyntaxNode &operator=(SyntaxNode &&) = delete;
    SyntaxNode &operator=(const SyntaxNode &) = delete;
    ~SyntaxNode() = default;

    static std::unique_ptr<SyntaxNode> FromTokens(std::span<const Token> tokens,
                                                  Logger &logger);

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

    bool IsTerminal()
    {
        return std::visit(
            overloaded{
                [](const TerminalData &terminalData) { return true; },
                [](const NonTerminalData &nonTernimalData) { return false; },
            },
            _data);
    }

  protected:
    /// Lefthand side of the production rule this object represents. Sometimes
    /// referred to as a syntax category. The name here is bound to change.
    /// Const because the nature of a a syntax node is dependent on the context
    /// of its syntax category.
    const std::string &_cat;

    /// Tokens consumed by this term.
    std::span<const Token> _tokens;

    std::variant<TerminalData, NonTerminalData> _data;
};
