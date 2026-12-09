/**
 * @file ATMService.hpp
 * @brief Service for coordinating banking operations on an account
 */

#pragma once

#include "Account.hpp"
#include "../factories/TransactionCreator.hpp"

namespace atm::services
{
    /**
     * @brief Coordinates deposit and withdraw operations
     *
     * Selects the appropriate transaction creator, creates transactions
     * and applies them to the associated Account. Financial invariants
     * are enforced by Account
     */
    class ATMService
    {
    public:
        /**
         * @brief Constructs a service for the specified account
         *
         * @param account Account used by the service, it must outlive the service
         */
        explicit ATMService(domain::Account &account);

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

    private:
        domain::Account &account_; ///< A ref to the account the ATM is currently working with

        /**
         * @brief Creates and applies a transaction using the specified creator
         *
         * @param creator Factory used to create the transaction
         * @param amount Transaction amount in cents
         * @return Result of applying the transaction to the associated account
         */
        domain::OperationResult execute(const factory::TransactionCreator &creator, std::int64_t amount) const;
    };
} // namespace atm::services
