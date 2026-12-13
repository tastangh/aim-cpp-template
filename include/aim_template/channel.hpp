#ifndef AIM_TEMPLATE_CHANNEL_HPP
#define AIM_TEMPLATE_CHANNEL_HPP

#include <array>
#include <cstddef>
#include <cstdint>
#include <string>

namespace aim_template {

struct Frame1553 {
    uint64_t timestamp_us{0};
    uint16_t command_word{0};
    uint16_t status_word{0};
    uint8_t word_count{0};
    std::array<uint16_t, 32> data{};
};

template <size_t Capacity>
class RingBuffer {
public:
    bool push(const Frame1553& frame) {
        if (count_ == Capacity) {
            ++dropped_;
            return false;
        }
        buf_[tail_] = frame;
        tail_ = (tail_ + 1) % Capacity;
        ++count_;
        return true;
    }

    bool pop(Frame1553& out) {
        if (count_ == 0) {
            return false;
        }
        out = buf_[head_];
        head_ = (head_ + 1) % Capacity;
        --count_;
        return true;
    }

    size_t size() const { return count_; }
    size_t dropped() const { return dropped_; }
    constexpr size_t capacity() const { return Capacity; }
    void clear() { head_ = tail_ = count_ = dropped_ = 0; }

private:
    std::array<Frame1553, Capacity> buf_{};
    size_t head_{0};
    size_t tail_{0};
    size_t count_{0};
    size_t dropped_{0};
};

class IMil1553Driver {
public:
    virtual ~IMil1553Driver() = default;
    virtual bool open(uint32_t module_id, uint32_t stream_id) = 0;
    virtual bool isOpen() const = 0;
    virtual bool sendFrame(const Frame1553& frame) = 0;
    virtual bool pollFrame(Frame1553& out) = 0;
    virtual void close() = 0;
};

class MockAimDriver final : public IMil1553Driver {
public:
    bool open(uint32_t module_id, uint32_t stream_id) override;
    bool isOpen() const override { return opened_; }
    bool sendFrame(const Frame1553& frame) override;
    bool pollFrame(Frame1553& out) override;
    void close() override;

    uint32_t moduleId() const { return module_id_; }
    uint32_t streamId() const { return stream_id_; }
    size_t droppedCount() const { return rx_queue_.dropped(); }

    static uint16_t packCommandWord(uint8_t rt, bool tx, uint8_t sa, uint8_t wc);

private:
    bool opened_{false};
    uint32_t module_id_{0};
    uint32_t stream_id_{0};
    RingBuffer<1024> rx_queue_{};
};

} // namespace aim_template

#endif // AIM_TEMPLATE_CHANNEL_HPP
