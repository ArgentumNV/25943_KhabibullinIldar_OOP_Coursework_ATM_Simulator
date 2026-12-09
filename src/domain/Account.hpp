/**
 * @file Account.hpp
 * @brief A bank account where money is kept
 */
#pragma once

#include <cstdint>
#include <string>
#include "OperationResult.hpp"
#include <stdexcept>
#include <limits>
#include <utility>

namespace atm::domain
{
    /**
     * @brief Account Class which is responsible for:
     * 1) Storing the account id
     * 2) Storing the current balance
     * 3) Show the balance
     * 4) Adding money to the account
     * 5) Withdraw money
     * 6) Prevent invalid transactions
     */
    class Account
    {
    public:
        /**
         * @brief Construct a new Account object
         *
         * @param id Unique account identifier
         * @param ownerId Id of the user owning this account
         * @param balance Initial balance in cents, defaults to 0
         * @throws std::invalid_argument If id or ownerId is empty, or balance is negative
         */
        explicit Account(std::string id, std::string ownerId, std::int64_t balance = 0);

        /**
         * @brief Get the account id
         *
         * @return const std::string& Account id
         */
        const std::string &id() const noexcept;

        /**
         * @brief Get the current balance in cents
         *
         * @return std::int64_t current balance in cents
         */
        std::int64_t balance() const noexcept;

        /**
         * @brief Get the id of the user owning this account
         *
         * @return const std::string& Owner user id
         */
        const std::string &ownerId() const noexcept;

        /**
         * @brief Withdraw money from account.
         *
         * @param amount money to withdraw, must be positive
         * @return OperationResult
         */
        OperationResult withdraw(std::int64_t amount);

        /**
         * @brief Deposit money to the account
         *
         * @param amount money to deposit
         * @return OperationResult
         */
        OperationResult deposit(std::int64_t amount);

    private:
        std::string id_;       ///< Account id
        std::int64_t balance_; ///< Current account balance in cents
        std::string ownerId_;  ///< Id of user owning this account
    };
} // namespace atm::domain