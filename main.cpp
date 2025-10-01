#include "Counter/Counter.h"
#include "GenHandler/RandHandler.h"
#include <iostream>

/**
 *      cmake -S . -B build     
 *      cmake --build build -j$(nproc) 
 *      option 2  (inside build dir): 
 *                      build ..   
 *                      cmake --build .
 *      ./build/src/exec-file  or  ./tests/runTests
 */


void run_with_generic_time() {
    std::shared_ptr<Counter> cntr = std::make_shared<Counter>();

    std::shared_ptr<RndHandler> b_handler =  std::make_shared<BRandHandler>(cntr);
    std::shared_ptr<RndHandler> a_handler =  std::make_shared<ARandHandler>(cntr);

    b_handler->start(50,100);
    a_handler->start(300, 500);
    std::this_thread::sleep_for(std::chrono::milliseconds(8000));

    a_handler->stop();
    b_handler->stop();
}


int main() {

    run_with_generic_time();
    return 0;
}