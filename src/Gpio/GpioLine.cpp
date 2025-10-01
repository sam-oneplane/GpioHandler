#include "Gpio/GpioLine.h"

GpioLine::GpioLine(const char* chipname, unsigned line_num)  {
    chip = gpiod_chip_open_by_name(chipname);
    line = gpiod_chip_get_line(chip, line_num);
    gpiod_line_request_both_edges_events(line, "real");
}

GpioLine::~GpioLine() {
    gpiod_line_release(line);
    if (chip) gpiod_chip_close(chip);
}

int GpioLine::read_event(struct gpiod_line_event* event) {
    return gpiod_line_event_read(line, event);
}

int GpioLine::wait_event(int timeout_ms) {
    timespec ts { timeout_ms / 1000, (timeout_ms % 1000) * 1000000 };
    return gpiod_line_event_wait(line, &ts);
}