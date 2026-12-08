#include "Transaction.hpp"
#include <stdexcept>

namespace atm::domain
{
    Transaction::
        Transaction(std::int64_t amount)
        : amount_{amount}
    {
        if (amount <= 0)
            throw std::invalid_argument{"The amount money of transaction must be positive"};
    }

    std::int64_t Transaction::amount() const noexcept { return amount_; }

} // namespace atm::domain