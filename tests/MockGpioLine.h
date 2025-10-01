#include "Gpio/Abstract/IGpioLine.h"
#include <gmock/gmock.h>

class MockGpioLine : public IGpioLine {
public:
    MOCK_METHOD(int, wait_event, (int timeout_ms), (override));
    MOCK_METHOD(int, read_event, (struct gpiod_line_event* event), (override));
};
