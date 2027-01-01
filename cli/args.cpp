#include "args.h"
#include "../src/grammar/notations/txt/txt.h"
#include "ProgramState.h"
#include "format.h"
#include "help.h"

#include <array>
#include <fstream>
#include <getopt.h>
#include <iostream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>

enum OptVals : short
{
    Verbose = 'v',
    // Tech notes:
    // * Long flags use values > 255 to avoid collisions with short flags (ASCII
    //   values).
    // * Note that if `<option>.flag` is a non-null pointer, `getopt_long`
    //   returns zero, so some of these aren't actually used. We still keep them
    //   around just in case things change in the future.
    Strict = 256,
    ShowTrace = 257,
    InputFile = 258,
    Grammar = 259,
    ReduceToDBin = 260,
};

std::array<option, 7> makeLongOpts(CommandLineArgs &clFlags)
{
    // Weird syntax here. `clFlags` is a reference type parameter, so this
    // points the options' flags at the addresses of the members of the caller's
    // `CommandLineFlags` instance.
    return std::array<option, 7>({
        option{
            .name = "verbose",
            .has_arg = no_argument,
            .flag = &clFlags.verbose,
            .val = Verbose,
        },
        option{
            .name = "grammar",
            .has_arg = required_argument,
            .flag = nullptr,
            .val = Grammar,
        },
        option{
            .name = "show-trace",
            .has_arg = required_argument,
            .flag = nullptr,
            .val = ShowTrace,
        },
        option{
            .name = "reduce-to-dbin", // DBIN = De Bruijn Index Notation
            .has_arg = no_argument,
            .flag = &clFlags.performDeBruijnReduction,
            .val = ReduceToDBin,
        },
        option{
            .name = "file",
            .has_arg = required_argument,
            .flag = nullptr,
            .val = InputFile,
        },
        option{
            .name = "strict",
            .has_arg = no_argument,
            .flag = &clFlags.strict,
            .val = 1, // TODO: Don't use 's' for this
        },
        {
            .name = nullptr,
            .has_arg = 0,
            .flag = nullptr,
            .val = 0,
        },
    });
}

int populateInput(ProgramState &programState)
{
    if (programState.commandLineArgs.inputFilepath == nullptr)
    {
        // Most likely an actual bug in the code.
        return 1;
    }

    std::ifstream inputFile(programState.commandLineArgs.inputFilepath);

    if (!inputFile)
    {
        // Non-fatal logical error
        printLine("Unable to open input file. Exiting...");
        return 1;
    }

    std::string line;
    while (std::getline(inputFile, line))
    {
        programState.rawInput +=
            line + ' '; // Lexer parses newline as whitespace/delim
    }

    if (inputFile.bad())
    {
        // Catastrophe
        printLine("Encountered unrecoverable I/O error while reading input "
                  "file. Exiting...");
        return 1;
    }

    if (!inputFile.eof())
    {
        // Shouldn't we have read the whole thing?
        printLine("Encountered logical error while reading input "
                  "file. Exiting...");
        return 1;
    }

    return 0;
}

void printUsage()
{
    // Expects one input: a string
    for (const auto &line : usageText())
    {
        printLine(line);
    }
}

int getInput(ProgramState &programState,
             const std::vector<std::string> &positionalArgs)
{
    if (programState.commandLineArgs.getInputFromFile == 0)
    {
        if (positionalArgs.empty())
        {
            printUsage();
            return 1;
        }

        // Get first positional arg
        programState.rawInput = positionalArgs[0];
    }
    else
    {
        if (populateInput(programState) != 0)
        {
            return 1;
        }
    }

    return 0;
}

int parseShowTraceArgString(ProgramState &programState, const std::string &arg)
{
    auto &traceFlags = programState.commandLineArgs.traceFlags;

    for (char flag : arg)
    {
        switch (flag)
        {
        case 'l':
            if (traceFlags.lex != 0)
            {
                printLine(duplicateTraceFlagWarningText(flag));
            }
            traceFlags.lex = 1;
            break;
        case 'p':
            if (traceFlags.parse != 0)
            {
                printLine(duplicateTraceFlagWarningText(flag));
            }
            traceFlags.parse = 1;
            break;
        case 'r':
            if (traceFlags.reduce != 0)
            {
                printLine(duplicateTraceFlagWarningText(flag));
            }
            traceFlags.reduce = 1;
            break;
        default:
            // Ignored
            for (const auto &line : unsupportedTraceFlagWarningText(flag))
            {
                printLine(line);
            }
        }
    }

    return 0;
}

// TODO: This should live in a non-code config file
std::unordered_map<std::string, std::unordered_set<std::string>>
grammarNameSynonyms()
{
    return {
        {
            "utlc",
            {
                "untyped-lambda-calculus",
            },
        },
        {
            "stlc",
            {
                "simply-typed-lambda-calculus",
            },
        },
    };
}

std::unordered_map<std::string, std::string> grammarTxtPaths()
{
    return {
        {"utlc", "grammars/txt/utlc"},
        {"stlc", "grammars/txt/stlc"},
    };
}

int parseGrammarSelection(ProgramState &programState,
                          const std::string &grammarName)
{
    std::string selected;
    for (const auto &[name, synonyms] : grammarNameSynonyms())
    {
        if (name == grammarName || synonyms.contains(name))
        {
            selected = name;
            break;
        }
    }

    if (!grammarTxtPaths().contains(selected))
    {
        throw std::runtime_error(
            "Internal: entry in grammar names has no txt path");
    }

    auto path = grammarTxtPaths()[selected];

    std::cout << "Selected grammar: " << selected << '\n';
    std::cout << "path: " << path << '\n';

    Logger deserializationLogger(Logger::Loud);

    auto maybeSpec = Txt::DeserializeGrammarSpec(path, deserializationLogger);

    if (!maybeSpec.has_value())
    {
        // throw std::runtime_error(std::format("Internal: Grammar definition at
        // \"{}\" is invalid", path));
        printTrace(deserializationLogger.PrettyPrintLogs());
        return 1;
    }

    const auto &spec = maybeSpec.value();

    programState.grammarSpec = spec;

    return 0;
}

int parseCommandLine(ProgramState &programState, int argc, char **argv)
{
    auto &commandLineArgs = programState.commandLineArgs;

    int opt;
    while ((opt = getopt_long(argc, argv, "",
                              makeLongOpts(commandLineArgs).data(), nullptr)) !=
           -1)
    {
        switch (opt)
        {
        case 0:
            break;
        case InputFile:
            commandLineArgs.getInputFromFile = 1;
            commandLineArgs.inputFilepath = optarg;
            break;
        case ShowTrace:
            if (parseShowTraceArgString(programState, optarg) != 0)
            {
                return 1;
            }
            break;
        case Grammar:
            if (parseGrammarSelection(programState, optarg) != 0)
            {
                return 1;
            }
            break;
        default:
            return 1; // Prints automatic error message
        }
    }

    std::vector<std::string> positionalArgs;
    for (int i = optind; i < argc; ++i)
    {
        positionalArgs.emplace_back(argv[i]);
    }

    if (getInput(programState, positionalArgs) != 0)
    {
        return 1;
    }

    // FIXME:
    if (programState.commandLineArgs.strict != 0)
    {
        // TODO: Does it make more sense to print this when this flag _isn't_
        // set?
        printLine("(Warning) Option '--strict' is currently always applied. "
                  "Non-strict "
                  "(prefix-parsing) is still under development.");
    }

    return 0;
}
