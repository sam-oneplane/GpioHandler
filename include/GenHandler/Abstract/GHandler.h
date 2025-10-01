#pragma once

#include "Counter/Counter.h"
#include "Gpio/Abstract/IGpioLine.h"
#include <memory>
#include <thread>
#include <future>
#include <iostream>
#include <vector>
#include <random>

constexpr int WAIT_EVENT {1000};

class GpioHandler {
public:
    GpioHandler(std::shared_ptr<Counter> counter): 
                h_counter(counter), 
                is_running(true) , 
                event{.ts{}, .event_type{0}} {}

    virtual ~GpioHandler() {if (worker.joinable()) worker.join();};
    void start() {worker = std::thread(&GpioHandler::handle_event, this, WAIT_EVENT);}
    void stop() {is_running.store(false); }

protected:

    virtual void handle_event(int) = 0;
    
    std::shared_ptr<Counter> h_counter;
    std::thread worker;
    std::atomic_bool is_running;
    std::shared_ptr<IGpioLine> gpio_line;
    struct gpiod_line_event event;
};