#pragma once
#include <cstddef>
#include <array>
#include <type_traits>
#include <optional>
#include <utility>

namespace avionics {
    template <typename T, std::size_t Capacity>
class RingBuffer {
    static_assert(Capacity > 0, "Capacity must be greater than zero");
    static_assert(std::is_trivially_copyable<T>::value, "T must be trivially copyable");

    public:
        [[nodiscard]] constexpr std::size_t capacity() const noexcept {
            return Capacity;
        }

        [[nodiscard]] constexpr std::size_t size() const noexcept {
            return count_;
        }

        [[nodiscard]] constexpr bool empty() const noexcept {
            return count_ == 0;
        }

        [[nodiscard]] constexpr bool full() const noexcept {
            return count_ == Capacity;
        }

        [[nodiscard]] constexpr bool push(const T& item) noexcept {
            if (full() == true) return false;
            buffer_[tail_] = item;
            tail_ = (tail_ + 1U) % Capacity;
            ++count_;
            return true;
        }

        [[nodiscard]] constexpr std::optional<T> pop() noexcept {
            if (empty() == true) return std::nullopt;
            T item = std::move(buffer_[head_]);
            head_ = (head_ + 1U) % Capacity;
            --count_;
            return item;
        }
        constexpr void clear() noexcept {
            head_ = 0U;
            tail_ = 0U;
            count_ = 0U;
        }

    private:
        std::array<T, Capacity> buffer_{};
        std::size_t head_ = 0;
        std::size_t tail_ = 0;
        std::size_t count_ = 0;
};
}