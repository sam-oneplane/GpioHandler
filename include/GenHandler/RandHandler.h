#pragma once

#include "GenHandler/Abstract/IHandler.h"

class ARandHandler: public RndHandler {
public:
    ARandHandler(std::shared_ptr<Counter> counter) : RndHandler(counter) {}

protected:
    void handle_event(int low, int high) override;
};

class BRandHandler: public RndHandler {
public:
    BRandHandler(std::shared_ptr<Counter> counter) : RndHandler(counter) {}
protected:
    void handle_event(int low, int high) override;
};

