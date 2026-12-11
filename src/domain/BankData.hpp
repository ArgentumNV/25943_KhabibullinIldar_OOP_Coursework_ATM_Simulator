/**
 * @file BankData.hpp
 * @brief In-memory storage of bank users, accounts and the transaction journal
 */

#pragma once

#include <vector>
#include "User.hpp"
#include "Account.hpp"
#include "TransactionJournal.hpp"

namespace atm::domain
{
    /**
     * @brief Storage of bank users, their accounts and the shared transaction journal
     *
     * Provides search identifiers and implements invariants:
     * user ids and card numbers are unique, an account can only be added
     * for an existing user. BankData does not implement financial operations
     * or authentication
     */
    class BankData
    {
    public:
        /**
         * @brief Adds a user to the bank
         *
         * Fails if a user with the same id or the same card number already exists
         *
         * @param user User to add, moved into storage on success
         * @return Success or an error describing why the user was rejected
         */
        OperationResult addUser(User user);

        /**
         * @brief Adds an account to the bank
         *
         * Fails if an account with the same id already exists or the owner
         * user does not exist
         *
         * @param account Account to add, moved into storage on success
         * @return Success or an error describing why the account was rejected
         */
        OperationResult addAccount(Account account);

        /**
         * @brief Finds a user by id
         *
         * @param id User id to search for
         * @return Pointer to the stored user, or nullptr if not found
         */
        const User *findUserById(const std::string &id) const noexcept;

        /**
         * @brief Finds a user by bank card number
         *
         * Used for login. Does not verify the PIN, only locates the user
         *
         * @param cardNumber Card number to search for
         * @return Pointer to the stored user, or nullptr if not found
         */
        const User *findUserByCardNumber(const std::string &cardNumber) const noexcept;

        /**
         * @brief Finds an account by id
         *
         * @param id Account id to search for
         * @return Pointer to the stored account, or nullptr if not found
         */
        Account *findAccountById(const std::string &id) noexcept;

        /**
         * @brief Finds an account by id (read-only version)
         *
         * @param id Account id to search for
         * @return Pointer to the stored account, or nullptr if not found
         */
        const Account *findAccountById(const std::string &id) const noexcept;

        /**
         * @brief Returns all accounts owned by the specified user
         *
         * Returns pointers to the stored accounts, not copies, so operations
         * affect the real accounts. An empty result is not an error
         *
         * @param userId Owner user id
         * @return New vector of pointers to the user's accounts
         */
        std::vector<Account *> accountsForUser(const std::string &userId);

        /**
         * @brief Returns all accounts owned by the specified user (read-only version)
         *
         * @param userId Owner user id
         * @return New vector of pointers to the user's accounts
         */
        std::vector<const Account *> accountsForUser(const std::string &userId) const;

        /**
         * @brief Returns the shared transaction journal
         *
         * Pass it together with an account to the ATMService constructor
         *
         * @return Reference to the journal
         */
        TransactionJournal &journal() noexcept;

        /**
         * @brief Returns the shared transaction journal (read-only version)
         *
         * @return Constant reference to the journal
         */
        const TransactionJournal &journal() const noexcept;

        /**
         * @brief Returns the number of stored users
         *
         * @return Number of users
         */
        std::size_t userCount() const noexcept;

        /**
         * @brief Returns the number of stored accounts
         *
         * @return Number of accounts
         */
        std::size_t accountCount() const noexcept;

        /**
         * @brief Returns all stored users (used for json)
         *
         * @return Constant reference to the users
         */
        const std::vector<User> &users() const noexcept { return users_; }

        /**
         * @brief Returns all stored accounts (used for json)
         *
         * @return Constant reference to the accounts
         */
        const std::vector<Account> &accounts() const noexcept { return accounts_; }

    private:
        std::vector<User> users_;       ///< Users of this bank
        std::vector<Account> accounts_; ///< Bank accounts
        TransactionJournal journal_;    ///< Shared transaction journal
    };
} // namespace atm::domain
