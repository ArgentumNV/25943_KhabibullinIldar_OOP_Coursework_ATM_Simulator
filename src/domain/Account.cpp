#include "Account.hpp"

namespace atm::domain
{
    Account::Account(std::string id, std::string ownerId, std::int64_t balance)
        : id_{std::move(id)}, balance_{balance}, ownerId_{std::move(ownerId)}
    {
        if (id_.empty())
            throw std::invalid_argument{"Account id must not be empty"};

        if (balance_ < 0)
            throw std::invalid_argument{"Account balance must not be negative"};

        if (ownerId_.empty())
            throw std::invalid_argument{"Account ownerId must not be empty"};
    }

    const std::string &Account::id() const noexcept { return id_; }

    std::int64_t Account::balance() const noexcept { return balance_; }

    const std::string &Account::ownerId() const noexcept { return ownerId_; }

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