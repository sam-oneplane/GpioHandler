// IGpioLine.h
#pragma once
#include <gpiod.h>

class IGpioLine {
public:
    virtual ~IGpioLine() = default;
    virtual int wait_event(int timeout_ms) = 0;
    virtual int read_event(struct gpiod_line_event* event) = 0;

};

