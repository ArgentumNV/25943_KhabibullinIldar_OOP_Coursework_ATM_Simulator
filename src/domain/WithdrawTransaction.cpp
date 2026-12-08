#include "WithdrawTransaction.hpp"
#include "Account.hpp"

namespace atm::domain
{
    WithdrawTransaction::WithdrawTransaction(std::int64_t amount)
        : Transaction{amount}
    {
    }

    TransactionType WithdrawTransaction::type() const noexcept { return TransactionType::Withdraw; }

    OperationResult WithdrawTransaction::apply(Account &acc) const
    {
        return acc.withdraw(amount());
    }

} // namespace atm::domain
