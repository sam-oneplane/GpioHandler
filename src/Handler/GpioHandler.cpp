#include "GenHandler/GpioHandler.h"
#include <future>


void BGpioHandler::handle_event(int wait_time_msec) {
    while (is_running.load()) {
        if (gpio_line->wait_event(wait_time_msec) > 0 &&
            gpio_line->read_event(&event) == 0) {
            if (event.event_type == GPIOD_LINE_EVENT_RISING_EDGE) {
                h_counter->increment();
            } else {
                std::this_thread::sleep_for(std::chrono::milliseconds(5));
            }
        }
    }
}



void AGpioHandler::handle_event(int wait_time_msec) {
    while (is_running.load()) {
        if (gpio_line->wait_event(wait_time_msec) > 0 &&
            gpio_line->read_event(&event) == 0) {
            if (event.event_type == GPIOD_LINE_EVENT_RISING_EDGE) {
                int last = h_counter->reset();
                auto fut = std::async(std::launch::async, [last]() {
                    std::cout << "A detected, B count since last A = " << last << std::endl;
                });
            } else {
                std::this_thread::sleep_for(std::chrono::milliseconds(5));
            }
        }
    }           
}

