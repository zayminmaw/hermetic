#include <iostream>
#include "account.hpp"

int main(void) {
    auto result = hermetic::Account::create("Asset:Cash", hermetic::AccountType::Asset);
    if (!result) {
        std::cerr << "failed to create account\n";
        return 1;
    }
    std::cout << "created account: " << result->name() << "\n";
    return 0;
}