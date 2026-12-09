/**
 * @file AuthService.hpp
 * @brief Card and PIN authentication service
 */

#pragma once

#include <string>
#include "../domain/BankData.hpp"
#include "../domain/OperationResult.hpp"
#include "PasswordHasher.hpp"

namespace atm::security
{
    /**
     * @brief Authenticates bank users by card number and PIN
     *
     * Depends on the PasswordHasher interface, not on a concrete hashing
     * algorithm. Failure messages do not reveal whether the card number
     * or the PIN was wrong
     */
    class AuthService
    {
    public:
        /**
         * @brief Construct a new AuthService object
         *
         * @param bankData Bank storage used to look up users, must outlive the service
         * @param hasher PIN hasher used for verification, must outlive the service
         */
        AuthService(domain::BankData &bankData, const PasswordHasher &hasher);

        /**
         * @brief Logs a user in by card number and PIN
         *
         * On success remembers the authenticated user, available via currentUser().
         * Unknown card and wrong PIN produce the same error message
         *
         * @param cardNumber Bank card number
         * @param pin Plain PIN to verify
         * @return Success or a generic authentication error
         */
        domain::OperationResult login(const std::string &cardNumber, const std::string &pin);

        /**
         * @brief Logs the current user out
         *
         */
        void logout() noexcept;

        /**
         * @brief Returns the authenticated user
         *
         * @return Pointer to the current user, or nullptr if nobody is logged in
         */
        const domain::User *currentUser() const noexcept;

    private:
        domain::BankData &bankData_;          ///< Bank storage with users and accounts
        const PasswordHasher &hasher_;        ///< Hasher used to verify PINs
        const domain::User *currentUser_{nullptr}; ///< Authenticated user, nullptr if none
    };
} // namespace atm::security
