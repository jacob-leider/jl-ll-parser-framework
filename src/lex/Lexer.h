#pragma once

#include "../grammar/GrammarSpec.h"
#include "../helpers/Flags.h"
#include "../helpers/Logger.h"

#include "Token.h"
#include <getopt.h>
#include <iostream>
#include <optional>
#include <regex>
#include <string>
#include <vector>

enum LexFlag
{
    AppendEndToken = 1 << 0,
};

class Lexer
{
  public:
    Lexer(const std::vector<TokenInfo> &tokenDefinitions);
    Lexer(Lexer &&) = default;
    Lexer(const Lexer &) = default;
    Lexer &operator=(Lexer &&) = default;
    Lexer &operator=(const Lexer &) = default;
    ~Lexer() = default;

    std::optional<std::vector<Token>> Tokenize(const std::string &input,
                                               Logger &logger, Flags flags);

  private:
    struct CompiledTokenInfo
    {
        TokenInfo info;
        std::regex compiledRegex;
    };

    friend Token::Token(const std::string &tokenType, const std::string &raw);

    std::vector<CompiledTokenInfo> _tokenDefinitions;
};
