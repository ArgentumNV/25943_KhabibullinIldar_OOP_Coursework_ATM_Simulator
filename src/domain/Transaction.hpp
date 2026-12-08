/**
 * @file Transaction.hpp
 * @brief Abstract interface for account transactions
 *
 *
 */

#pragma once

#include <cstdint>
#include "OperationResult.hpp"

namespace atm::domain
{
    class Account;

    /**
     * @brief Type of money transaction
     *
     */
    enum class TransactionType
    {
        Deposit,  ///< Money will be added to the account
        Withdraw, ///< Money will be withdrawn from the account
    };

    /**
     * @brief An abstract base class representing a bank account transaction
     *
     * Stores a transaction money amount and defines the interface for transaction.
     */
    class Transaction
    {
    public:
        /**
         * @brief Construct a new Transaction object with money amount
         *
         * @param amount of money in cents
         */
        explicit Transaction(std::int64_t amount);

        /**
         * @brief Destroy the Transaction object
         */
        virtual ~Transaction() = default;

        /**
         * @brief Returns amount of transactions money in cents
         *
         * @return std::int64_t money in cents
         */
        std::int64_t amount() const noexcept;

        /**
         * @brief Returns the Transactions type
         *
         * @return TransactionType
         */
        virtual TransactionType type() const noexcept = 0;

        /**
         * @brief Apply a transaction to the specified account
         *
         *  The method does not save data or update
         * the transaction journal.
         *
         * @param acc Account to which the operation is applied
         * @return Success or an error describing why the operation failed
         */
        virtual OperationResult apply(Account &acc) const = 0;

    private:
        std::int64_t amount_; ///< the amount of money in cents for this transaction
    };
} // namespace atm::domain