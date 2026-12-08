#include "Account.hpp"

namespace atm::domain
{
    Account::Account(std::string id, std::int64_t balance)
        : id_{std::move(id)}, balance_{balance}
    {
        if (id_.empty())
        {
            throw std::invalid_argument{"ID must not be empty"};
        }

        if (balance_ < 0)
        {
            throw std::invalid_argument{"Balance must not be negative"};
        }
    }

    const std::string &Account::id() const noexcept { return id_; }

    std::int64_t Account::balance() const noexcept { return balance_; }

    OperationResult Account::withdraw(std::int64_t amount)
    {
        if (amount <= 0)
        {
            return OperationResult::failure("The amount of money to be withdrawn must be positive");
        }

        if (amount > balance_)
        {
            return OperationResult::failure("Insufficient funds");
        }
        balance_ -= amount;
        return OperationResult::ok();
    }

    OperationResult Account::deposit(std::int64_t amount)
    {
        if (amount <= 0)
            return OperationResult::failure("The amount of money to be deposited must be positive");
        if (amount > std::numeric_limits<std::int64_t>::max() - balance_)
            return OperationResult::failure("The amount of money will overflow balance");

        balance_ += amount;
        return OperationResult::ok();
    }

} // namespace atm::domain