#include "SyntaxNode.h"

#include <cstddef>
#include <format>
#include <span>
#include <string>
#include <utility>
#include <variant>

TerminalData::operator std::string() const { return {}; }

NonTerminalData::operator std::string() const
{
    //
    std::string out;
    for (size_t i = 0; i < _subs.size(); i++)
    {
        out += std::string(*_subs[i]);
        if (i < _subs.size() - 1)
        {
            out += ", ";
        }
    }
    return out;
}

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
                std::string tokensStr;
                for (size_t i = 0; i < _tokens.size(); i++)
                {
                    tokensStr += _tokens[i].raw();
                    if (i < _tokens.size() - 1)
                    {
                        tokensStr += ", ";
                    }
                }
                return std::format("{{Symbol: {}, Subs: {}}}", _cat, tokensStr);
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
