#include <cstddef>
#include <format>
#include <getopt.h>
#include <iostream>
#include <span>
#include <string>
#include <vector>

#include "ProgramState.h"
#include "args.h"
#include "format.h"
#include "lex.h"
#include "parse.h"

/// Basic structure of the command line output during a phase is
/// 1. Header [always] ("Phase: *")
/// 2. Status [always] ("Status: success|failure - *")
/// 3. Output [always] ("Output: *")
/// 4. Trace [sometimes] ("Trace|Output: ...")

std::string formatProductionRule(std::string lhs,
                                 std::vector<std::vector<std::string>> rhs)
{
    std::string out = std::format("{} ::= ", lhs);

    for (size_t i = 0; i < rhs.size(); i++)
    {
        if (i > 0)
        {
            out += " | ";
        }

        const auto &ruleVariant = rhs[i];
        for (size_t j = 0; j < ruleVariant.size(); j++)
        {
            if (j > 0)
            {
                out += ", ";
            }

            out += ruleVariant[j];
        }
    }

    return out;
}

int main(int argc, char **argv)
{

    ProgramState programState{};

    if (parseCommandLine(programState, argc, argv) != 0)
    {
        return 1;
    }

    // Tokenization
    if (doTokenization(programState) != 0)
    {
        return 1;
    }

    // Parsing
    if (doParsing(programState) != 0)
    {
        return 1;
    }

    /*
    // Alpha conversion/reduction
    if (programState.commandLineArgs.performDeBruijnReduction !=
            0
        && doReduction(programState) != 0)
    {
        return 1;
    }
    */

    return 0;
}
