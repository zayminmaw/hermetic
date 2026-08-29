#pragma once

#include <random>
#include <cstdint>
#include <array>

namespace hermetic {
    template<typename Tag>
    class Id {
        public:
            static Id generate() {
                std::array<std::uint8_t, 16> bytes{};
                std::random_device rd;
                for (auto& b: bytes) b = static_cast<std::uint8_t>(rd());
                return Id(bytes);
            }

            const std::array<std::uint8_t, 16>& bytes() const {return bytes_;}

            bool operator==(const Id& other) const {
                return bytes_ == other.bytes_;
            }
            
        private:
            explicit Id(std::array<std::uint8_t, 16> bytes): bytes_(bytes) {}
            std::array<std::uint8_t, 16> bytes_;
    };

    struct AccountTag {};
    struct EntryTag {};
    struct TransactionTag {};

    using AccountId = Id<AccountTag>;
    using EntryId = Id<EntryTag>;
    using TransactionId = Id<TransactionTag>;
}