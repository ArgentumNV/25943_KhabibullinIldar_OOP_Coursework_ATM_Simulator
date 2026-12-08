/**
 * @file WithdrawCreator.hpp
 * @brief Declaration of a creator for withdraw transactions
 */

#pragma once

#include "TransactionCreator.hpp"
#include <memory>

namespace atm::factory
{
    /**
     * @brief Creator that produces WithdrawTransaction objects
     */
    class WithdrawCreator final : public TransactionCreator
    {
    public:
        /**
         * @brief Creates a withdrawal transaction
         *
         * @param amount Amount to withdraw, in cents
         * @return Owning pointer to the created transaction
         */
        std::unique_ptr<domain::Transaction> create(std::int64_t amount) const override;
    };

} // namespace atm::factory
