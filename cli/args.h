#pragma once

#include "ProgramState.h"
#include <array>
#include <getopt.h>
#include <string>
#include <vector>

std::array<option, 7> makeLongOpts(CommandLineArgs &clFlags);

int parseCommandLine(ProgramState &programState, int argc, char **argv);
