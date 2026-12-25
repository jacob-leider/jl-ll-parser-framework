#pragma once

#include "GrammarSpec.h"
#include "ProductionRule.h"

#include <optional>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <variant>
#include <vector>

/// Basically stores the same information a `GrammarSpec` stores, but stores
/// additional computed resources like terminal symbols (which are well-defined,
/// but implicit in a `GrammarSpec`) and a rule index
class Grammar
{
  public:
    Grammar(const GrammarSpecBNF &grammarSpec);
    Grammar(Grammar &&) = default;
    Grammar(const Grammar &) = default;
    Grammar &operator=(Grammar &&) = default;
    Grammar &operator=(const Grammar &) = default;
    ~Grammar() = default;

    [[nodiscard]] const auto &StartSymbols() const { return _startSymbols; }

    [[nodiscard]] const auto &ProductionRules() const
    {
        return _indexedProductionRules.productionRules;
    }

    [[nodiscard]] const auto &TerminalSymbols() const
    {
        return _terminalSymbols;
    }

    [[nodiscard]] const auto &UnreachableSymbols() const
    {
        return _unreachableSymbols;
    }

    [[nodiscard]] const auto &TerminalRules() const
    {
        return _indexedTerminalRules.rules;
    }

    [[nodiscard]] std::optional<ProductionRuleBNF>
    ProductionRuleFor(const std::string &symbol) const;

    [[nodiscard]] bool IsTerminalSymbol(const std::string &symbol) const;

    // TODO: Add a "prune" method that gets rid of unused symbols and their
    // rules

  private:
    /// Set of nonterminal symbols that may root a syntax tree. By default, this
    /// is all nonterminals.
    std::vector<std::string> _startSymbols;
    /// Terminal symbols of the grammar. These correspond to tokens from lexer
    /// output.
    std::unordered_set<std::string> _terminalSymbols;
    /// Anything appearing in a production rule that is unreachable from the
    /// provided/default start symbols.
    /// TODO: Ensure that these don't include terminal symbols
    std::unordered_set<std::string> _unreachableSymbols;
    /// Production rules, indexed by symbol
    IndexedProductionRuleSet _indexedProductionRules;
    /// Terminal rules, indexed by symbol
    IndexedTerminalRuleSet _indexedTerminalRules;
    /// Terminal symbols unreachable from any of `_startSymbols`
    std::unordered_set<std::string> _unreachableTerminalSymbols;
};
