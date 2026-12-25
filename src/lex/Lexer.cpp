#include "Lexer.h"
#include <format>
#include <optional>
#include <regex>
#include <string>
#include <vector>

static constexpr std::string SkippableWhitespace = " \t\n\r\f\v";

Lexer::Lexer(const GrammarSpecBNF &grammarSpec) : _grammar(Grammar(grammarSpec))
{
    _tokenDefinitions.reserve(grammarSpec.terminalRules.size());
    for (const auto &tokenInfo : grammarSpec.terminalRules)
    {
        auto compiledRegex = std::regex(tokenInfo.pattern);
        _tokenDefinitions.emplace_back(tokenInfo, compiledRegex);
    }
}

std::optional<std::vector<Token>> Lexer::Tokenize(const std::string &input,
                                                  Logger &logger, Flags flags)
{
    std::vector<Token> tokens;
    size_t pos = 0;
    while (pos < input.size())
    {
        // 1. Move to the next non-whitespace character. Whitespace characters
        // are ignored.
        pos = input.find_first_not_of(SkippableWhitespace, pos);
        if (pos == std::string::npos)
        {
            // Trailing whitespace. Abort.
            break;
        }

        // 2. Try to match any token.
        static auto regexFlags = std::regex_constants::match_continuous;
        std::smatch match;

        size_t failCount = 0;
        for (const auto &info : _tokenDefinitions)
        {
            if (std::regex_search(input.cbegin() + static_cast<long>(pos),
                                  input.cend(), match, info.compiledRegex,
                                  regexFlags))
            {
                // Accept first match
                break;
            }

            failCount++;
        }

        // If we didn't match anything, we've failed.
        if (_tokenDefinitions.size() <= failCount)
        {
            // TODO: Point to the position in the error output
            logger.Log(std::format(
                "Unexpected character sequence {}... at position {}",
                input[pos], pos));
            return {std::nullopt};
        }

        auto matchRaw = match.str(0);
        auto matchedSize = matchRaw.size();

        if (matchedSize == 0)
        {
            // TODO: Point to the position in the error output
            logger.Log(std::format(
                "Matched an empty string. Patterns cannot match empty "
                "strings to ensure lexing will terminate. Name: {}, Pattern: "
                "{}",
                _tokenDefinitions[failCount].info.symbol,
                _tokenDefinitions[failCount].info.pattern));
            return {std::nullopt};
        }

        // We didn't fail. Construct a token.
        auto tok =
            Token(_tokenDefinitions[failCount].info.symbol, match.str(0));

        tokens.push_back(tok);

        // Advance.
        pos += matchedSize;
    }

    if (flags.Test(AppendEndToken))
    {
        tokens.push_back(Token::MakeEndToken());
    }

    return tokens;
}
