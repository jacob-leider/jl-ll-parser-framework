#pragma once

#include "GrammarSpec.h"
#include "ProductionRule.h"

#include <string>
#include <unordered_map>
#include <unordered_set>
#include <variant>
#include <vector>

using RuleVariant = std::vector<std::string>;

class Grammar
{
  public:
    Grammar(const GrammarSpec &grammarSpec);
    Grammar(Grammar &&) = default;
    Grammar(const Grammar &) = default;
    Grammar &operator=(Grammar &&) = default;
    Grammar &operator=(const Grammar &) = default;
    ~Grammar() = default;

    const auto &StartSymbols() { return _startSymbols; }
    auto &ProductionRules() { return _productionRules; }
    const auto &TerminalSymbols() { return _terminalSymbols; }

  private:
    void ConsumeRuleChoice(const ProductionRuleSpec &rule);
    void ConsumeRuleConcat(const ProductionRuleSpec &rule);

    /// Set of syntax categories that may root a syntax tree. By default, this
    /// is all syntax categories.
    std::vector<std::string> _startSymbols;

    /// Set of production rules that form the grammar, indexed by their
    /// syntax categories (lefthand side names).
    std::unordered_map<std::string, std::vector<RuleVariant>> _productionRules;

    /// Terminal symbols of the grammar. These correspond to tokens from lexer
    /// output.
    std::unordered_set<std::string> _terminalSymbols;
};
