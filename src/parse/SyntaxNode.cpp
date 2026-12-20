#include "SyntaxNode.h"

#include <cstddef>
#include <format>
#include <functional>
#include <optional>
#include <span>
#include <string>
#include <utility>
#include <vector>

SyntaxNode::SyntaxNode(std::string cat, std::span<Token> tokens,
                       std::optional<std::vector<SyntaxNode>> subs)
    : _cat(std::move(cat)), _tokens(std::nullopt), _tokensSpan(tokens),
      _subs(std::move(subs))
{
}

SyntaxNode::SyntaxNode(std::string cat, std::vector<Token> tokens,
                       std::optional<std::vector<SyntaxNode>> subs)
    : _cat(std::move(cat)), _tokens(tokens), _tokensSpan(_tokens.value()),
      _subs(std::move(subs))
{
}

template <class T> static std::string vec2str(std::vector<T> vec)
{
    std::string out;
    for (size_t i = 0; i < vec.size(); i++)
    {
        out += std::string(vec[i]);
        if (i < vec.size() - 1)
        {
            out += ", ";
        }
    }
    return out;
}

template <class T>
static std::string span2str(std::span<const T> vec,
                            const std::function<std::string(const T &)> &func)
{
    std::string out;
    for (size_t i = 0; i < vec.size(); i++)
    {
        out += func(vec[i]);
        if (i < vec.size() - 1)
        {
            out += ", ";
        }
    }
    return out;
}

SyntaxNode::operator std::string() const
{
    if (IsTerminal())
    {
        return std::format("{{Symbol: {}, Tokens: {}}}", _cat,
                           span2str<Token>(_tokensSpan, [](const auto &tok)
                                           { return tok.raw(); }));
    }

    return std::format("{{Symbol: {}, Subs: [{}]}}", _cat,
                       vec2str(_subs.value()));
};

size_t SyntaxNode::size() const { return _tokensSpan.size(); }

const std::string &SyntaxNode::cat() const { return _cat; }
