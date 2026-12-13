#include "aim_template/channel.hpp"

#include <chrono>
#include <iomanip>
#include <iostream>
#include <string>

int main(int argc, char** argv) {
    const bool bench = (argc > 1 && std::string(argv[1]) == "--bench");

    aim_template::MockAimDriver driver;
    driver.open(0, 1);

    if (bench) {
        std::cout << "word_count,frames,elapsed_ms,mframes_per_sec,latency_ns\n";
        const uint8_t sizes[] = {1, 4, 8, 16, 32};
        const int total_frames = 200000;
        for (uint8_t wc : sizes) {
            aim_template::Frame1553 f{};
            f.command_word = aim_template::MockAimDriver::packCommandWord(1, false, 2, wc);
            f.status_word = static_cast<uint16_t>(1u << 11);
            f.word_count = wc;
            for (uint8_t i = 0; i < wc; ++i) {
                f.data[i] = static_cast<uint16_t>(0x1553u + i);
            }

            aim_template::Frame1553 out{};
            const auto t0 = std::chrono::steady_clock::now();
            for (int n = 0; n < total_frames; ++n) {
                f.timestamp_us = static_cast<uint64_t>(n);
                driver.sendFrame(f);
                driver.pollFrame(out);
            }
            const auto t1 = std::chrono::steady_clock::now();
            const double elapsed_ms = std::chrono::duration<double, std::milli>(t1 - t0).count();
            const double mfps = (total_frames / 1e6) / (elapsed_ms / 1e3);
            const double lat_ns = (elapsed_ms * 1e6) / total_frames;

            std::cout << static_cast<int>(wc) << "," << total_frames << ","
                      << std::fixed << std::setprecision(3) << elapsed_ms << ","
                      << mfps << "," << lat_ns << "\n";
        }
        driver.close();
        return 0;
    }

    aim_template::Frame1553 tx{};
    tx.timestamp_us = 1000;
    tx.command_word = aim_template::MockAimDriver::packCommandWord(3, true, 5, 4);
    tx.status_word = static_cast<uint16_t>(3u << 11);
    tx.word_count = 4;
    tx.data = {0x1111, 0x2222, 0x3333, 0x4444};
    driver.sendFrame(tx);

    aim_template::Frame1553 rx{};
    if (driver.pollFrame(rx)) {
        std::cout << "Polled frame: cmd=0x" << std::hex << std::setw(4) << std::setfill('0')
                  << rx.command_word << " status=0x" << std::setw(4) << rx.status_word
                  << std::dec << " wc=" << static_cast<int>(rx.word_count) << "\n";
    }
    driver.close();
    return 0;
}
