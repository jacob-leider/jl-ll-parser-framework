#include "SyntaxNode.h"

#include <cstddef>
#include <format>
#include <functional>
#include <span>
#include <string>
#include <utility>
#include <variant>
#include <vector>

TerminalData::operator std::string() const { return {}; }

NonTerminalData::NonTerminalData(std::vector<SyntaxNode> subs)
    : _subs(std::move(subs))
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
                            std::function<std::string(const T &)> func)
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

NonTerminalData::operator std::string() const { return vec2str(_subs); }

SyntaxNode::operator std::string() const
{
    return std::visit(
        overloaded{
            [this](const NonTerminalData &nonTerminalData)
            {
                return std::format("{{Symbol: {}, Subs: [{}]}}", _cat,
                                   std::string(nonTerminalData));
            },
            [this](const TerminalData &terminalData)
            {
                return std::format("{{Symbol: {}, Subs: {}}}", _cat,
                                   span2str<Token>(_tokens, [](const auto &t)
                                                   { return t.raw(); }));
            },
        },
        _data);
};

SyntaxNode::SyntaxNode(const std::string &cat, std::span<Token> tokens,
                       NonTerminalData nonTernimalData)
    : _cat(cat), _tokens(tokens), _data(std::move(nonTernimalData))
{
}

SyntaxNode::SyntaxNode(const std::string &cat, std::span<Token> tokens,
                       TerminalData terminalData)
    : _cat(cat), _tokens(tokens), _data(std::move(terminalData))
{
}

size_t SyntaxNode::size() const { return _tokens.size(); }

const std::string &SyntaxNode::cat() const { return _cat; }
