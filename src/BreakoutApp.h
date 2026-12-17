#pragma once
#include "sald.h"

class BreakoutApp : public Sald::Application
{
public:
    explicit BreakoutApp(const Sald::ApplicationOptions &options = {});
    ~BreakoutApp();
};