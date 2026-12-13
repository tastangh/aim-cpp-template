#include "aim_template/channel.hpp"

#include <cstdlib>
#include <iostream>

#define CHECK(cond)                                                              \
    do {                                                                         \
        if (!(cond)) {                                                           \
            std::cerr << "CHECK FAILED at line " << __LINE__ << ": " #cond "\n"; \
            return EXIT_FAILURE;                                                 \
        }                                                                        \
    } while (0)

int main() {
    aim_template::RingBuffer<4> rb;
    aim_template::Frame1553 f{};
    for (uint64_t i = 0; i < 4; ++i) {
        f.timestamp_us = i + 10;
        CHECK(rb.push(f));
    }
    CHECK(rb.size() == 4);
    CHECK(!rb.push(f));
    CHECK(rb.dropped() == 1);

    aim_template::Frame1553 out{};
    CHECK(rb.pop(out) && out.timestamp_us == 10);
    CHECK(rb.size() == 3);

    aim_template::MockAimDriver drv;
    CHECK(!drv.isOpen());
    CHECK(!drv.sendFrame(f));
    CHECK(drv.open(0, 1));
    CHECK(drv.isOpen());
    CHECK(!drv.open(0, 1));

    const uint16_t cw = aim_template::MockAimDriver::packCommandWord(5, true, 12, 32);
    CHECK(((cw >> 11) & 0x1Fu) == 5);
    CHECK(((cw >> 10) & 0x1u) == 1);
    CHECK(((cw >> 5) & 0x1Fu) == 12);
    CHECK((cw & 0x1Fu) == 0);

    f.command_word = cw;
    f.word_count = 32;
    CHECK(drv.sendFrame(f));
    CHECK(drv.pollFrame(out) && out.command_word == cw);
    drv.close();
    CHECK(!drv.isOpen());

    std::cout << "All AIM C++17 template tests passed.\n";
    return EXIT_SUCCESS;
}
