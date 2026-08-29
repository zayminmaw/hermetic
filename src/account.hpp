#pragma once

#include <expected>
#include <string>
#include "id.hpp"

namespace hermetic {

    enum class AccountType {
        // Debit: value receiver
        Asset,
        Expense,
        // Credit: value giver / source
        Liability,
        Equity,
        Revenue
    };

    enum class AccountError {
        EmptyName,
    };

    class Account {
        private:
            Account(AccountId id, std::string name, AccountType type): name_(std::move(name)), type_(type), id_(id) {}
            std::string name_;
            AccountType type_;
            AccountId id_;
            
        public:
            const AccountId& id() const { return id_; }
            const std::string& name() const { return name_; }
            const AccountType type() const { return type_; }

            static std::expected<Account, AccountError> create(std::string name, AccountType type) {
                if (name.empty()) {
                    return std::unexpected(AccountError::EmptyName);
                }
                return Account(AccountId::generate(), std::move(name), type);
            }
    };
}