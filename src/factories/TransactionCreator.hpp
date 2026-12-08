/**
 * @file TransactionCreator.hpp
 * @brief Factory method interface for creating creating Transactions
 */
#pragma once

#include <memory>
#include "Transaction.hpp"

namespace atm::factory
{
    /**
     * @brief Abstract creator that defines the Factory method for transactions
     *
     * Derived creators specify which concrete Transaction type is created
     */
    class TransactionCreator
    {
    public:
        /**
         * @brief Destroy the Transaction Creator object
         *
         */
        virtual ~TransactionCreator() = default;

        /**
         * @brief Creates a transaction with the specified amount
         *
         * @param amount Transaction amount in cents
         * @return Owning Pointer to the new created transaction
         */
        virtual std::unique_ptr<domain::Transaction> create(std::int64_t amount) const = 0;
    };

} // namespace atm::factory
