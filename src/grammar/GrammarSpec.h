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
    std::vector<ProductionRule> productionRules;
    std::vector<TokenInfo> terminalSymbolDefinitions;
};

std::vector<ProductionRule>
ReduceToConcatRules(const std::vector<ProductionRule> &productionRules);
