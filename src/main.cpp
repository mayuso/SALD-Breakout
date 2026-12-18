#include "GameLayer.h"

int main(int argc, char **argv)
{
    return Sald::Run<GameLayer>({.Title = "SALD Breakout", .Width = 1280, .Height = 720}, argc, argv);
}
