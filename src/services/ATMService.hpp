/**
 * @file ATMService.hpp
 * @brief Service for coordinating banking operations on an account
 */

#pragma once

#include "Account.hpp"
#include "../factories/TransactionCreator.hpp"
#include "../domain/TransactionJournal.hpp"

namespace atm::services
{
    /**
     * @brief Coordinates account operations and records successful transactions
     *
     * Financial invariants are enforced by Account. The service uses
     * transaction creators and stores successful operations in a journal.
     */
    class ATMService
    {
    public:
        /**
         * @brief Constructs a service for the specified account
         *
         * @param account Account used by the service
         * @param journal Journal storing successful operations
         */
        explicit ATMService(domain::Account &account, domain::TransactionJournal &journal);

        /**
         * @brief Returns the current account balance
         *
         * @return Current balance in cents
         */
        std::int64_t balance() const noexcept;

        /**
         * @brief Deposits money into the specified account
         *
         * Uses DepositCreator to create and execute a deposit transaction
         *
         * @param amount Amount to deposit, in cents
         * @return Success or an error describing why the operation failed
         */
        domain::OperationResult deposit(std::int64_t amount) const;

        /**
         * @brief Withdraws money from the specified account
         *
         * Uses WithdrawCreator to create and execute a withdrawal transaction.
         *
         * @param amount Amount to withdraw, in cents
         * @return Success or an error describing why the operation failed
         */
        domain::OperationResult withdraw(std::int64_t amount) const;

        /**
         * @brief Returns the transaction history of the associated account
         *
         * @return New vector containing records for this account
         */
        std::vector<domain::TransactionRecord> history() const;

    private:
        domain::Account &account_; ///< A ref to the account the ATM is currently working with

        domain::TransactionJournal &journal_; ///< A ref to the journal where completed transactions are recorded

        /**
         * @brief Creates and applies a transaction using the specified creator
         *Adds a TransactionRecord to the journal only after successful execution.
         *
         * @param creator Factory used to create the transaction
         * @param amount Transaction amount in cents
         * @return Result of applying the transaction to the associated account
         */
        domain::OperationResult execute(const factory::TransactionCreator &creator, std::int64_t amount) const;
    };
} // namespace atm::services
