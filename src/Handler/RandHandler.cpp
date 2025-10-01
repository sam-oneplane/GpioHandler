
#include "GenHandler/RandHandler.h"

void BRandHandler::handle_event(int low, int high) {   
    std::mt19937 rng{std::random_device{}()};
    std::uniform_int_distribution<> dist(low, high);

    while (is_running.load()){
        std::this_thread::sleep_for(std::chrono::milliseconds(dist(rng))); // simulate B
        h_counter->increment();
    }
}

void ARandHandler::handle_event(int low, int high) {
    std::mt19937 rng{std::random_device{}()};
    std::uniform_int_distribution<> dist(low, high);

    while (is_running.load()){
        std::this_thread::sleep_for(std::chrono::milliseconds(dist(rng))); // simulate B
        int cntr = h_counter->reset();
        auto fut = std::async(std::launch::async, [cntr]() {
            std::cout << "A detected, B count since last A = " << cntr << std::endl;
        });  
    }
}

