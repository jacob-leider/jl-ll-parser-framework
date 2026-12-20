#include "lex/Lexer.h"
#include "lex/stlc.h"
#include "lex/untypedlambdacalculus.h"
#include <array>
#include <cstddef>
#include <getopt.h>

int main(int argc, char **argv)
{
    // Defaults
    bool verbose = false;

    const std::array<option, 3> long_opts = {
        option{
            .name = "verbose",
            .has_arg = no_argument,
            .flag = nullptr,
            .val = 'v',
        },
        {
            .name = nullptr,
            .has_arg = 0,
            .flag = nullptr,
            .val = 0,
        },
    };

    // Flags
    int opt;
    while ((opt = getopt_long(argc, argv, "v", long_opts.data(), nullptr)) !=
           -1)
    {
        switch (opt)
        {
        case 'v':
            verbose = true;
            break;
        default:
            return 1; // Prints automatic error message
        }
    }

    // Positional args
    std::vector<std::string> positional_args;
    for (int i = optind; i < argc; ++i)
    {
        positional_args.emplace_back(argv[i]);
    }

    // TEST
    Lexer lexer(UntypedLambdaCalculusTokens());

    return 0;
}
