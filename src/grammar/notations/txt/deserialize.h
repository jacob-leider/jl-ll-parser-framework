#pragma once

#include "../../../helpers/Logger.h"
#include "../../GrammarSpec.h"
#include "constants.h"
#include "io.h"

#include <filesystem>
#include <fstream>
#include <iostream>
#include <istream>
#include <optional>
#include <sstream>

namespace Txt
{

std::optional<ProductionRule> StringToProductionRule(const std::string &ruleStr,
                                                     Logger &logger);

std::optional<TerminalRule> StringToTerminalRule(const std::string &ruleStr,
                                                 Logger &logger);

std::optional<GrammarSpec> DeserializeGrammarSpec(const TxtPaths &txtPaths,
                                                  Logger &logger);

std::optional<GrammarSpec> DeserializeGrammarSpec(const std::string &path,
                                                  Logger &logger);

} // namespace Txt
