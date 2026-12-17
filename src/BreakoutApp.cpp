#include "BreakoutApp.h"
#include "GameLayer.h"

const unsigned int SCREEN_WIDTH = 1280;
const unsigned int SCREEN_HEIGHT = 720;

BreakoutApp::BreakoutApp(const Sald::ApplicationOptions &options)
    : Sald::Application(SCREEN_WIDTH, SCREEN_HEIGHT, options)
{
    PushLayer(new GameLayer(SCREEN_WIDTH, SCREEN_HEIGHT));
}

BreakoutApp::~BreakoutApp()
{
}
