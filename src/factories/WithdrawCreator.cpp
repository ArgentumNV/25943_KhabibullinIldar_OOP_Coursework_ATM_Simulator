#include "WithdrawCreator.hpp"
#include "../domain/WithdrawTransaction.hpp"

namespace atm::factory
{
    std::unique_ptr<domain::Transaction> WithdrawCreator::create(std::int64_t amount) const
    {
        return std::make_unique<domain::WithdrawTransaction>(amount);
    }
} // namespace atm::factory
