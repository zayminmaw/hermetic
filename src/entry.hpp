#pragma once

#include <expected>
#include "account_id.hpp"
#include "entry_id.hpp"
#include "money.hpp"

namespace hermetic {
    enum class Direction {
        Debit, 
        Credit,
    };

    enum class EntryError {
        ZeroAmount 
    };

    class Entry {
        public:
            static std::expected<Entry, EntryError> create(AccountId account_id, Money amount, Direction direction) {
                if (amount.minor_units() == 0){
                    return std::unexpected(EntryError::ZeroAmount);
                }
                return Entry(EntryId::generate(), account_id, amount, direction);
            }

            const EntryId& id() const {return id_;}
            const AccountId& account_id() const {return account_id_;}
            Money amount() const {return amount_;}
            Direction direction() const {return direction_;}
        
        private:
            Entry(EntryId id, AccountId account_id, Money amount, Direction direction) 
                : id_(id), account_id_(account_id), amount_(amount), direction_(direction){}
            
            EntryId id_;
            AccountId account_id_;
            Money amount_;
            Direction direction_;

    };
}