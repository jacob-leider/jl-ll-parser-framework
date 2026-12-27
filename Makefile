# Magic variables:
# 	$@ - Target name
# 	$< - Filename of first prereq
# 	$^ - All prerequisites separated by spaces, with duplicates removed
# 	$? - All prerequisites newer than the target, separated by spaces
# 	$+ - All prerequisites separated by spaces, keeping duplicates in order
# 	$* - The stem matched by % in a pattern rule
# 	$% - The target member name when the target is an archive (e.g., lib.a(foo.o))

CXX = clang++
CXXFLAGS = -glldb -O0 --std=c++20 -I/opt/homebrew/include
# -MMD generates .d files (ignoring system headers)
# -MP adds phony targets for headers so Make doesn't error if a header is deleted
DEPFLAGS := -MMD -MP

BUILD_DIR = build

TEST_SRCS = tests/main.cpp

CLI_SRCS = cli/format.cpp \
					 cli/args.cpp \
					 cli/lex.cpp \
					 cli/main.cpp \
					 cli/parse.cpp \
					 cli/help.cpp

SRCS = src/parse/SyntaxNode.cpp \
			 src/parse/Parser.cpp \
			 src/grammar/Grammar.cpp \
			 src/grammar/GrammarSpec.cpp \
			 src/grammar/ProductionRule.cpp \
			 src/grammar/ProductionRuleBNF.cpp \
			 src/grammar/TerminalRule.cpp \
			 src/grammar/notations/txt.cpp \
			 src/lex/Lexer.cpp \
			 src/lex/Token.cpp \
			 src/helpers/Flags.cpp \
			 src/helpers/Logger.cpp


GRAMMAR_SRCS = grammars/utlc.cpp \
							 grammars/stlc.cpp

TEST_OBJS = $(patsubst %.cpp,$(BUILD_DIR)/%.o,$(TEST_SRCS))
CLI_OBJS = $(patsubst %.cpp,$(BUILD_DIR)/%.o,$(CLI_SRCS))
GRAMMAR_OBJS = $(patsubst %.cpp,$(BUILD_DIR)/%.o,$(GRAMMAR_SRCS))

OBJS = $(patsubst %.cpp,$(BUILD_DIR)/%.o,$(SRCS))

all: main test

main: $(GRAMMAR_OBJS) $(OBJS) $(CLI_OBJS)
	$(CXX) $(CXXFLAGS) $^ -o $@

test: $(GRAMMAR_OBJS) $(OBJS) $(TEST_OBJS)
	$(CXX) $(CXXFLAGS) $^ -o $@

build/%.o: %.cpp
	@mkdir -p $$(dirname $@); # Since we may end up nesting directories in `build`
	$(CXX) $(CXXFLAGS) $(DEPFLAGS) -c $< -o $@

# Include all generated dependency files (the '-' ignores errors on first build)
-include $(DEPS)

clean:
	# -f suppresses output when the files/directories don't exist
	rm -rf build
	rm -rf test.dSYM # debug symbols
	rm -rf main.dSYM # debug symbols
	rm -f main
	rm -f test


.PHONY: all clean

