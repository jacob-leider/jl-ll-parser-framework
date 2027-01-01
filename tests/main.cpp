#include "../cli/format.h"
#include "../src/grammar/notations/txt/txt.h"
#include <format>
#include <iostream>
#include <string>

int main()
{
    Logger deserializationLogger(Logger::Loud);

    auto maybeSpec =
        Txt::DeserializeGrammarSpec("grammars/txt/utlc", deserializationLogger);

    if (!maybeSpec.has_value())
    {
        printTrace(deserializationLogger.PrettyPrintLogs());

        return 1;
    }

    const auto &spec = maybeSpec.value();

    std::cout << "Start:\n";
    for (const auto &symbol : spec.startSymbols)
    {
        std::cout << std::format("- {}\n", symbol);
    }

    std::cout << "Non-Terminals:\n";
    for (const auto &rule : spec.productionRules)
    {
        std::cout << std::format("- {}\n", std::string(rule));
    }

    std::cout << "Terminals:\n";
    for (const auto &rule : spec.terminalRules)
    {
        std::cout << std::format("- {}\n", std::string(rule));
    }

    Logger serializationLogger(Logger::Loud);
    auto res =
        Txt::SerializeGrammarSpec(spec, "examples/utlc/", serializationLogger);

    if (res != 0)
    {
        printTrace(serializationLogger.PrettyPrintLogs());

        return 1;
    }

    // The file closes automatically when
    // 'file' goes out of scope, though
    // you can explicitly call
    // file.close();
    return 0;
}
