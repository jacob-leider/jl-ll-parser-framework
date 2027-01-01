#include "serialize.h"
#include "../../../helpers/Logger.h"
#include "../../GrammarSpec.h"
#include "../../ProductionRule.h"
#include "../../TerminalRule.h"
#include "io.h"

#include <format>
#include <fstream>
#include <optional>
#include <string>
#include <utility>
#include <vector>

namespace Txt
{

std::string ProductionRuleToString(const ProductionRule &rule)
{
    std::string out;
    out += rule.lhs;
    out += ' ';
    out += DefSymbol;
    for (const auto &symbol : rule.rhs)
    {
        out += ' ';
        out += symbol;
    }
    return out;
}

std::string TerminalRuleToString(const TerminalRule &rule)
{
    std::string out;
    out += rule.symbol;
    out += ' ';
    out += DefSymbol;
    out += ' ';
    out += rule.pattern;
    return out;
}

int SerializeStartSymbols(const std::vector<std::string> &startSymbols,
                          std::ofstream &out, Logger &logger)
{
    for (const auto &symbol : startSymbols)
    {
        if (!(out << std::format("{}\n", symbol)))
        {
            logger.Log("(Error) Failed to write start symbol to output file");

            return 1;
        }
    }

    return 0;
}

int SerializeProductionRules(const std::vector<ProductionRule> &rules,
                             std::ofstream &out, Logger &logger)
{
    for (const auto &rule : rules)
    {
        if (!(out << std::format("{}\n", ProductionRuleToString(rule))))
        {
            logger.Log(
                "(Error) Failed to write production rule to output file");

            return 1;
        }
    }

    return 0;
}

int SerializeTerminalRules(const std::vector<TerminalRule> &rules,
                           std::ofstream &out, Logger &logger)
{
    for (const auto &rule : rules)
    {
        if (!(out << std::format("{}\n", TerminalRuleToString(rule))))
        {
            logger.Log("(Error) Failed to write terminal rule to output file");

            return 1;
        }
    }

    return 0;
}

int SerializeGrammarSpec(const GrammarSpec &grammarSpec, TxtWriter txtWriter,
                         Logger &logger)
{
    if (SerializeStartSymbols(grammarSpec.startSymbols,
                              txtWriter.startSymbolsStream, logger) != 0)
    {
        logger.Log("(Error) Failed to serialize start symbols");
        return 1;
    }

    if (SerializeProductionRules(grammarSpec.productionRules,
                                 txtWriter.productionRulesStream, logger) != 0)
    {
        logger.Log("(Error) Failed to serialize production rules");
        return 1;
    }

    if (SerializeTerminalRules(grammarSpec.terminalRules,
                               txtWriter.terminalSymbolsStream, logger) != 0)
    {
        logger.Log("(Error) Failed to serialize terminal rules");
        return 1;
    }

    return 0;
}

int SerializeGrammarSpec(const GrammarSpec &grammarSpec,
                         const std::string &path, Logger &logger)
{
    auto maybeTxtWriter = CreateDirectoriesAndOpenOutputStreams(path, logger);

    if (!maybeTxtWriter.has_value())
    {
        logger.Log("(Error) Couldn't open TXT output streams");

        return 1;
    }

    auto txtWriter = std::move(maybeTxtWriter.value());

    return SerializeGrammarSpec(grammarSpec, std::move(txtWriter), logger);
}

} // namespace Txt
