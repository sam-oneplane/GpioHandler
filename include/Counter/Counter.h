#pragma once

#include <atomic>


class Counter {
public:
    Counter(): cntr_p(0) {}
    void increment() {cntr_p.fetch_add(1);}
    int reset() {int prev = cntr_p.exchange(0); return prev; }
    int load() {return cntr_p.load();}
private:
    std::atomic<int> cntr_p;
};
