#pragma once

#include <cstdint>
#include <expected>

namespace hermetic {
    enum class MoneyError {
        Negative
    };

    class Money {
        public:
            static std::expected<Money, MoneyError> from_minor_units(std::int64_t minor_units) {
                if (minor_units < 0) {
                    return std::unexpected(MoneyError::Negative);
                }
                return Money(minor_units);
            }

            std::int64_t minor_units() const {return minor_units_;}

            bool operator==(const Money& other) const {
                return minor_units_ == other.minor_units_;
            }

            Money operator+(const Money& other) const {
                return Money(minor_units_ + other.minor_units_);
            }

        private:
            explicit Money(std::int64_t minor_units): minor_units_(minor_units) {};
            std::int64_t minor_units_;
    };
}