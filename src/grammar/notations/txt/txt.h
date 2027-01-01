#pragma once

#include "deserialize.h"
#include "serialize.h"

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

// TODO: Rename everything in here. I'm not just being nitpicky here. A lot of
// these names are genuinely misleading as they have not been updated with the
// functionality they contain.

// TODO: Make the logger parameter optional. This sucks because it either needs
// to be a raw pointer or a `std::optional<std::reference_wrapper<Logger>>`
