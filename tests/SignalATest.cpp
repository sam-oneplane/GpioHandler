#include "GenHandler/GpioHandler.h"
#include "MockGpioLine.h"
#include "Counter/Counter.h"
#include <gtest/gtest.h>

TEST(SignalATest, HandlesOneEvent) {
    auto counter = std::make_shared<Counter>();
    counter->increment();
    counter->increment();

    auto mockLine = std::make_shared<MockGpioLine>();

    // struct gpiod_line_event event {.ts{}, .event_type{GPIOD_LINE_EVENT_RISING_EDGE}};

    EXPECT_CALL(*mockLine, wait_event(testing::_))
        .WillRepeatedly(testing::Return(1));
    EXPECT_CALL(*mockLine, read_event(testing::_))
        .WillRepeatedly(testing::Return(0));

    std::shared_ptr<AGpioHandler> signalA = std::make_shared<AGpioHandler>(counter, mockLine);

    signalA->start();
    std::this_thread::sleep_for(std::chrono::milliseconds(20));
    signalA->stop();

    EXPECT_EQ(counter->load(), 2);
}


TEST(SignalBTest, HandlesOneEvent) {
    auto counter = std::make_shared<Counter>();
    counter->increment();

    auto mockLine = std::make_shared<MockGpioLine>();

    // struct gpiod_line_event event {.ts{}, .event_type{GPIOD_LINE_EVENT_RISING_EDGE}};

    EXPECT_CALL(*mockLine, wait_event(testing::_))
        .WillRepeatedly(testing::Return(1));
    EXPECT_CALL(*mockLine, read_event(testing::_))
        .WillRepeatedly(testing::Return(0));

    std::shared_ptr<BGpioHandler> signalB = std::make_shared<BGpioHandler>(counter, mockLine);

    signalB->start();
    std::this_thread::sleep_for(std::chrono::milliseconds(50));
    signalB->stop();

    EXPECT_EQ(counter->load(), 1);
}
