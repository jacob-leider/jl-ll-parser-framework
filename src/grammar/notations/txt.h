#pragma once

#include "../../grammar/GrammarSpec.h"
#include "../../grammar/ProductionRule.h"
#include "../../grammar/TerminalRule.h"

#include <filesystem>
#include <optional>
#include <string>
#include <vector>

/// TXT Format
///
/// This is a not-very-ergonomic format for serializing grammars that I came up
/// with on the fly. It is actually a directory with three files: start.txt,
/// terminals.txt, nonterminals.txt. As you could probably infer, start.txt is a
/// list of start symbols, terminals.txt stores token definitions (or "terminal
/// rules"), and nonterminals.txt stores nonterminal symbol definitions
/// (production rules).
///
/// Side note #1: The original plan for this format was for everything to be in
/// one TXT file (hence the name). Separating start symbols, terminals and
/// non-terminals ended up being a little cleaner, so I abandoned that idea, but
/// am keeping the name. After all, the files involved are still txt files.
///
/// Side note #2: Symbol names are strictly alpha. I will not be changing this.
/// It keeps things simple.

// TODO: Rename everything in here. And throw it all in a namespace while you're
// at it.

// A wise man once said that naming things is the second (or possibly tied at
// first) hardest thing in computer science. That may have been an
// understatement. I cannot for the life of me decide what reading a file and
// producing an object should be called. Deserialization? Extraction? Parsing?
// TODO: Figure it out.

constexpr auto DefSymbol = "::=";

std::optional<std::vector<ProductionRule>>
StringToProductionRuleSet(const std::vector<std::string> &ruleStrs);

std::optional<ProductionRule>
StringToProductionRule(const std::string &ruleStr);

std::optional<TerminalRule> StringToTerminalRule(const std::string &ruleStr);

std::optional<std::vector<TerminalRule>>
StringToTerminalRuleSet(const std::vector<std::string> &ruleStrs);

constexpr auto StartSymbolsFileName = "start.txt";
constexpr auto TerminalSymbolsFileName = "terminals.txt";
constexpr auto NonterminalSymbolsFileName = "nonterminals.txt";

/// NOTE: This function and its name are remnants of a previous sturcture. I'm
/// keeping it around because it could theoretically be useful to remove the
/// restrictions on the serialized structure.
std::optional<GrammarSpec>
GrammarSpecFromFiles(const std::string &startSymbolsFile,
                     const std::string &nonTerminalsFile,
                     const std::string &terminalsFile);

std::optional<GrammarSpec> DeserializeGrammarSpec(const std::string &path);

// TODO: Serialization function.
