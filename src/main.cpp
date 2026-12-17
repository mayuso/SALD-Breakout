#include "BreakoutApp.h"

#include <cstdio>

int main(int argc, char **argv)
{
    // Engine options: --screenshot <path>, --frames N, --fixed-dt
    Sald::ApplicationOptions options = Sald::ApplicationOptions::FromCommandLine(argc, argv);
    if (!options.Error.empty())
    {
        std::fprintf(stderr, "sald-breakout: %s\n", options.Error.c_str());
        return 2;
    }

    BreakoutApp breakoutApp(options);
    return breakoutApp.Run();
}
