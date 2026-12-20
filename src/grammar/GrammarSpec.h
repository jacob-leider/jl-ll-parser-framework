#pragma once

#include "ProductionRule.h"
#include <string>
#include <vector>

struct TokenInfo
{
    std::string pattern;
    std::string name;
};

struct GrammarSpec
{
    std::vector<std::string> startSymbols;
    std::vector<ProductionRuleSpec> productionRules;
    std::vector<TokenInfo> terminalSymbolDefinitions;
};
