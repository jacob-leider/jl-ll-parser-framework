#include "../src/grammar/notations/txt.h"
#include <format>
#include <iostream>
#include <string>

int main()
{

    auto maybeSpec = DeserializeGrammarSpec("grammars/txt/utlc");

    if (!maybeSpec.has_value())
    {
        std::cout << "Brother...\n";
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

    // The file closes automatically when
    // 'file' goes out of scope, though
    // you can explicitly call
    // file.close();
    return 0;
}
