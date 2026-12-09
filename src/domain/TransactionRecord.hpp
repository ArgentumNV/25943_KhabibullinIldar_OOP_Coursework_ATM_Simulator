/**
 * @file TransactionRecord.hpp
 * @brief Defines the immutable record about completed transaction
 */

#pragma once

#include <string>
#include "Transaction.hpp"
#include <stdexcept>

namespace atm::domain
{
    /**
     * @brief Immutable record of a completed account transaction
     *
     * Contains transaction details captured after successful execution
     * The record does not perform any financial operations
     */
    class TransactionRecord
    {
    public:
        /**
         * @brief Construct a new Transaction Record object
         *
         * @param id Unique record identifier
         * @param accountId Identifier of the associated account
         * @param type Type of the completed transaction
         * @param amount Transaction amount in cents
         * @param balanceAfter Account balance after the transaction, in cents
         * @param timestamp Completion time in ISO 8601 format
         */
        explicit TransactionRecord(std::string id, std::string accountId, TransactionType type,
                                   std::int64_t amount, std::int64_t balanceAfter, std::string timestamp)
            : id_{std::move(id)}, accountId_{std::move(accountId)},
              type_{type}, amount_{amount}, balanceAfter_{balanceAfter},
              timestamp_{std::move(timestamp)}
        {
            if (id_.empty())
                throw std::invalid_argument("TransactionRecord id must be not empty");
            if (accountId_.empty())
                throw std::invalid_argument("TransactionRecord accountId must be not empty");
            if (amount_ < 0)
                throw std::invalid_argument("TransactionRecord amount must be positive");
            if (balanceAfter_ < 0)
                throw std::invalid_argument("TransactionRecord balanceAfter must not be negative");
            if (timestamp_.empty())
                throw std::invalid_argument("TransactionRecord timestamp must be not empty");
        }

        /**
         * @brief Returns the unique transaction record id
         *
         * @return const std::string&
         */
        const std::string &id() const noexcept { return id_; }

        /**
         * @brief Returns the id of the account with which this transaction connected
         *
         * @return const std::string&
         */
        const std::string &accountId() const noexcept { return accountId_; }

        /**
         * @brief Returns the transaction type
         *
         * @return TransactionType
         */
        TransactionType type() const noexcept { return type_; }

        /**
         * @brief Returns the transaction amount in cents
         *
         * @return std::int64_t
         */
        std::int64_t amount() const noexcept { return amount_; }

        /**
         * @brief Returns the account balance after completed transaction
         *
         * @return std::int64_t
         */
        std::int64_t balanceAfter() const noexcept { return balanceAfter_; }

        /**
         * @brief Returns the completed transaction timestamp
         *
         * @return const std::string&
         */
        const std::string &timestamp() const noexcept { return timestamp_; }

    private:
        std::string id_; ///< ID of the completed transaction
        std::string accountId_;
        TransactionType type_;      ///< Type of completed transaction (Deposit/Withdraw)
        std::int64_t amount_;       ///< Transaction amount in cents
        std::int64_t balanceAfter_; ///< Balance in cents after transaction
        std::string timestamp_;     ///< The time at which the transaction was completed
    };
} // namespace atm::domain
