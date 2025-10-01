#pragma once

#include <gpiod.h>
#include <memory>
#include <csignal>
#include <iostream>
#include "Gpio/Abstract/IGpioLine.h"

class GpioLine : IGpioLine {
public:
    GpioLine(const char* chipname, unsigned line_num) ;
    ~GpioLine() ;

    int wait_event(int timeout_ms) override;
    int read_event(struct gpiod_line_event* event) override;
    
protected:
    gpiod_chip* chip;
    gpiod_line* line;
};