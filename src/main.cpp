#include <iostream>
#include <vector>
#include "account.hpp"
#include "entry.hpp"
#include "transaction.hpp"

int main() {
    using namespace hermetic;

    auto cash = Account::create("Asset:Cash", AccountType::Asset);
    auto sales = Account::create("Revenue:Sales", AccountType::Revenue);

    if (!cash || !sales) {
        std::cerr << "Failed to create accounts\n";
        return 1;
    }

    auto amount = Money::from_minor_units(1000);
    if (!amount) {
        std::cerr << "Failed to create amount\n";
        return 1;
    }

    auto debit_entry = Entry::create(cash->id(), *amount, Direction::Debit);
    auto credit_entry = Entry::create(sales->id(), *amount, Direction::Credit);

    if (!debit_entry || !credit_entry) {
        std::cerr << "Failed to create entries\n";
        return 1;
    }

    std::vector<Entry> entries{*debit_entry, *credit_entry};

    auto txn = Transaction::create(std::move(entries));

    if (txn) {
        std::cout << "Transaction balanced. " << txn->entries().size() << " entries.\n";
    } else {
        std::cout << "Transaction failed to balance.\n";
    }

    return 0;
}