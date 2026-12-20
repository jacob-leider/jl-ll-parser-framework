#include "help.h"
#include <format>
#include <string>

constexpr auto programName = "./main";

std::vector<std::string> usageText()
{
    return {
        std::format("Usage: {} <expr>", programName),
        std::format("       {} -f <path>", programName),
    };
}

std::string duplicateTraceFlagWarningText(char flag)
{
    return std::format(
        "(Warning) Duplicate --show-trace flag '{}' has no effect.", flag);
}

// TODO: We need some uniform way to present multi-line warnings cleanly. For
// traces, we have heading *, then |. Here, we have nothing, then >, which is
// not as clean.
std::vector<std::string> unsupportedTraceFlagWarningText(char flag)
{
    return {
        std::format("(Warning) Unsupported --show-trace flag '{}' ignored.",
                    flag),
        "> Supported --show-trace flags:",
        "> 1. 'l' - lex",
        "> 2. 'p' - parse",
        "> 3. 'r' - reduce (ignored if no --reduce* option is supplied)",
    };
}
