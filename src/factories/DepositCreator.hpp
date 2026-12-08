/**
 * @file DepositCreator.hpp
 * @brief Declaration of a creator for deposit transactions
 */

#pragma once

#include "TransactionCreator.hpp"
#include <memory>

namespace atm::factory
{
    /**
     * @brief Creator that produce DepositTransaction objects
     */
    class DepositCreator final : public TransactionCreator
    {
    public:
        /**
         * @brief Creates a deposit transaction
         *
         * @param amount Amount to deposit in cents
         * @return Owning pointer to the created transaction
         */
        std::unique_ptr<domain::Transaction> create(std::int64_t amount) const override;
    };

} // namespace atm::factory
