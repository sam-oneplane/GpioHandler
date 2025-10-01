#pragma once

#include "Counter/Counter.h"
#include <memory>
#include <thread>
#include <future>
#include <iostream>
#include <vector>
#include <random>



class RndHandler {
public:
    RndHandler(std::shared_ptr<Counter> counter): h_counter(counter), is_running(true) {}

    virtual ~RndHandler() {if (worker.joinable()) worker.join();};
    
    void start(int low, int high)  {worker = std::thread(&RndHandler::handle_event, this, low, high);}
    void stop() {is_running.store(false); }

protected:

    virtual void handle_event(int low, int high) = 0;
    
    std::shared_ptr<Counter> h_counter;
    std::thread worker;
    std::atomic_bool is_running;
};