#include "Grammar.h"
#include "GrammarSpec.h"
#include "ProductionRule.h"
#include <format>
#include <stdexcept>

Grammar::Grammar(const GrammarSpecBNF &grammarSpec)
    : _indexedProductionRules(IndexProductionRules(grammarSpec.productionRules))
{
    _startSymbols = GetStartSymbols(grammarSpec);
    _indexedProductionRules = IndexProductionRules(grammarSpec.productionRules);
    _indexedTerminalRules = IndexTerminalRules(grammarSpec.terminalRules);

    auto [terminalSymbols, unreachableSymbols] =
        FindTerminalAndUnreachableSymbols(_startSymbols,
                                          _indexedProductionRules);

    _terminalSymbols = terminalSymbols;

    for (const auto &terminalRule : grammarSpec.terminalRules)
    {
        auto terminalSymbol = terminalRule.symbol;
        if (!_terminalSymbols.contains(terminalSymbol))
        {
            // Symbol is defined but never used. Not throw-worthy.
            _unreachableTerminalSymbols.insert(terminalSymbol);
        }
    }

    // TODO: Goal is to throw if a terminal symbol is found with no spec
    for (const auto &terminalSymbol : _terminalSymbols)
    {
        auto maybeRule = _indexedTerminalRules.Get(terminalSymbol);
        if (!maybeRule.has_value())
        {
            // Rule us used but not defined. Throw-worthy.
            throw std::runtime_error(std::format(
                "Terminal symbol '{}' is reachable from given start symbols, "
                "but no terminal rule is defined for it. What do you expect me "
                "to do when I come across a {}?",
                terminalSymbol, terminalSymbol));
        }
    }

    _unreachableSymbols = unreachableSymbols;
}

std::optional<ProductionRuleBNF>
Grammar::ProductionRuleFor(const std::string &symbol) const
{
    return _indexedProductionRules.Get(symbol);
}

bool Grammar::IsTerminalSymbol(const std::string &symbol) const
{
    return _terminalSymbols.contains(symbol);
}
