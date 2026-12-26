#include "parse.h"
#include "../src/grammar/Grammar.h"
#include "../src/grammar/GrammarSpec.h"
#include "../src/parse/Parser.h"
#include "ProgramState.h"
#include "format.h"

#include <span>
#include <string>

// TODO: Move more strings to help.h

int doParsing(ProgramState &programState)
{
    printLine(formatHeader1("Phase: Parse"));

    auto &commandLineArgs = programState.commandLineArgs;
    if (!programState.tokens.has_value())
    {
        // TODO: Handle
        // Internal error. There should be no way to call this when
        // `programState.tokens` is nullopt.
        return 1;
    }

    auto &tokens = programState.tokens.value();

    /*
    Flags parseFlags;
    if (commandLineArgs.strict != 0)
    {
        parseFlags.Set(MustConsumeAllTokens);
    }
    */

    programState.grammarSpec.Validate();

    Grammar grammar(programState.grammarSpec);

    Parser parser(Grammar(programState.grammarSpec));
    Logger logger(Logger::Loud);
    programState.parsedTerm = parser.ParseTokenSequence(tokens, logger);
    bool parserPassed = programState.parsedTerm.has_value();

    printLine(formatHeader2(
        parserPassed ? "Status: success - Term is syntactically valid."
                     : "Status: failure - "
                       "Term is "
                       "syntactically "
                       "invalid."));

    printLine(formatHeader2(
        "Output: " +
        (parserPassed ? std::string(*programState.parsedTerm) : "<null>")));

    if (commandLineArgs.traceFlags.parse != 0)
    {
        // TODO: The header ("Trace:") should be part of `printTrace`.
        printLine(formatHeader2("Trace:"));
        printTrace(logger.PrettyPrintLogs());
    }

    if (parserPassed)
    {
        return 0;
    }

    // Parsing failed

    // TODO: This doesn't really fit with the current "header 1, header
    // 2, line" scheme.
    printLine(formatHeader2("Exiting..."));

    return 1;
}
