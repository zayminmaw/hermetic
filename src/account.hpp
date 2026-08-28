#pragma once

#include <expected>
#include <string>

namespace hermetic {

    enum class AccountType {
        Asset,
        Liability,
        Equity,
        Revenue,
        Expense
    };

    enum class AccountError {
        EmptyName,
    };

    class Account {
        private:
            Account(std::string name, AccountType type): name_(std::move(name)), type_(type) {}
            std::string name_;
            AccountType type_;
            
        public:
            const std::string& name() const { return name_; }
            const AccountType type() const { return type_; }

            static std::expected<Account, AccountError> create(std::string name, AccountType type) {
                if (name.empty()) {
                    return std::unexpected(AccountError::EmptyName);
                }
                return Account(std::move(name), type);
            }
    };
}