#pragma once

#include "GenHandler/Abstract/GHandler.h"
#include "Gpio/Abstract/IGpioLine.h"


class BGpioHandler : public GpioHandler {
public:
    // using Handler::Handler;
    BGpioHandler(std::shared_ptr<Counter> counter, std::shared_ptr<IGpioLine> gpio) :
                 GpioHandler(counter), gpio_line(gpio){}

protected:
    void handle_event(int) override;
    std::shared_ptr<IGpioLine> gpio_line;
};

class AGpioHandler : public GpioHandler {
public:
    // using Handler::Handler;
    AGpioHandler(std::shared_ptr<Counter> counter, std::shared_ptr<IGpioLine> gpio) : 
                GpioHandler(counter), gpio_line(gpio) {}

protected:
    void handle_event(int) override;
    std::shared_ptr<IGpioLine> gpio_line;
};