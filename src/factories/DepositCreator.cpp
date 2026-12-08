#include "DepositCreator.hpp"
#include "../domain/DepositTransaction.hpp"

namespace atm::factory
{
    std::unique_ptr<domain::Transaction> DepositCreator::create(std::int64_t amount) const
    {
        return std::make_unique<domain::DepositTransaction>(amount);
    }
} // namespace atm::factory
