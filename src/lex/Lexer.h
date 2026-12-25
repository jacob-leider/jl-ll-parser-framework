#pragma once

#include "../grammar/GrammarSpec.h"
#include "../helpers/Flags.h"
#include "../helpers/Logger.h"

#include "../grammar/Grammar.h"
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
    Lexer(const GrammarSpecBNF &grammarSpec);
    Lexer(Lexer &&) = default;
    Lexer(const Lexer &) = default;
    Lexer &operator=(Lexer &&) = default;
    Lexer &operator=(const Lexer &) = default;
    ~Lexer() = default;

    std::optional<std::vector<Token>> Tokenize(const std::string &input,
                                               Logger &logger, Flags flags);

  private:
    struct CompiledTokenSpec
    {
        TerminalRule info;
        std::regex compiledRegex;
    };

    friend Token::Token(const std::string &tokenType, const std::string &raw);

    Grammar _grammar;
    std::vector<CompiledTokenSpec> _tokenDefinitions;
};
