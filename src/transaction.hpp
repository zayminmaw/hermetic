#pragma once

#include <expected>
#include <vector>
#include "entry.hpp"
#include "id.hpp"

namespace hermetic {
    enum class TransactionError {
        EmptyEntries,
        Unbalanced
    };

    class Transaction {
        public:
            static std::expected<Transaction, TransactionError> create(std::vector<Entry> entries) {
                if (entries.empty()) {
                    return std::unexpected(TransactionError::EmptyEntries);
                }

                Money debit_total = Money::from_minor_units(0).value();
                Money credit_total = Money::from_minor_units(0).value();

                for (const auto& entry: entries) {
                    if (entry.direction() == Direction::Debit) {
                        debit_total = debit_total + entry.amount();
                    } else {
                        credit_total = credit_total + entry.amount();
                    }
                }

                if (!(debit_total == credit_total)) {
                    return std::unexpected(TransactionError::Unbalanced);
                }

                return Transaction(TransactionId::generate(), std::move(entries));
            }

            const TransactionId& id() const {return id_ ;}
            const std::vector<Entry>& entries() const {return entries_;}

        private:
            Transaction(TransactionId id, std::vector<Entry> entries): id_(id), entries_(std::move(entries)) {}

            TransactionId id_;
            std::vector<Entry> entries_;
    };
}