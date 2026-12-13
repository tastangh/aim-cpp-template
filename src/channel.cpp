#include "aim_template/channel.hpp"

namespace aim_template {

bool MockAimDriver::open(uint32_t module_id, uint32_t stream_id) {
    if (opened_) {
        return false;
    }
    module_id_ = module_id;
    stream_id_ = stream_id;
    rx_queue_.clear();
    opened_ = true;
    return true;
}

bool MockAimDriver::sendFrame(const Frame1553& frame) {
    if (!opened_) {
        return false;
    }
    return rx_queue_.push(frame);
}

bool MockAimDriver::pollFrame(Frame1553& out) {
    if (!opened_) {
        return false;
    }
    return rx_queue_.pop(out);
}

void MockAimDriver::close() {
    rx_queue_.clear();
    opened_ = false;
}

uint16_t MockAimDriver::packCommandWord(uint8_t rt, bool tx, uint8_t sa, uint8_t wc) {
    const uint8_t encoded_wc = (wc == 32) ? 0 : (wc & 0x1Fu);
    return static_cast<uint16_t>(
        ((rt & 0x1Fu) << 11) |
        ((tx ? 1u : 0u) << 10) |
        ((sa & 0x1Fu) << 5) |
        encoded_wc);
}

} // namespace aim_template
