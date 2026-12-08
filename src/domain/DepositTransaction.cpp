#include "DepositTransaction.hpp"
#include "Account.hpp"

namespace atm::domain
{
    DepositTransaction::DepositTransaction(std::int64_t amount)
        : Transaction{amount}
    {
    }

    TransactionType DepositTransaction::type() const noexcept
    {
        return TransactionType::Deposit;
    }

    OperationResult DepositTransaction::apply(Account &acc) const
    {
        return acc.deposit(amount());
    }
} // namespace atm::domain
