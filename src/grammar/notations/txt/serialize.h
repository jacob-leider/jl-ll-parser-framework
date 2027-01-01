#include "../../../helpers/Logger.h"
#include "../../GrammarSpec.h"
#include "../../ProductionRule.h"
#include "../../TerminalRule.h"
#include "io.h"

#include <iostream>

namespace Txt
{

std::string ProductionRuleToString(const ProductionRule &rule);

std::string TerminalRuleToString(const TerminalRule &rule);

/// Serialize a grammar
///
/// @return int 0 on success
int SerializeGrammarSpec(const GrammarSpec &grammarSpec,
                         const std::string &path, Logger &logger);

} // namespace Txt
