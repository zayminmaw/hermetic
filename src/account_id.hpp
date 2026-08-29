#pragma once

#include <random>
#include <cstdint>
#include <array>

namespace hermetic {
    class AccountId {
        public:
            static AccountId generate() {
                std::array<std::uint8_t, 16> bytes{};
                std::random_device rd;
                for (auto& b: bytes) b = static_cast<std::uint8_t>(rd());
                return AccountId(bytes);
            }

            const std::array<std::uint8_t, 16>& bytes() const {return bytes_;}

            bool operator==(const AccountId& other) const {
                return bytes_ == other.bytes_;
            }
            
        private:
            explicit AccountId(std::array<std::uint8_t, 16> bytes): bytes_(bytes) {}
            std::array<std::uint8_t, 16> bytes_;
    };
}