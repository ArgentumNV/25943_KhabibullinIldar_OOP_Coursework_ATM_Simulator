/**
 * @file User.hpp
 * @brief Defines bank client, not active session
 */

#pragma once

#include <string>
#include <stdexcept>
#include <utility>

namespace atm::domain
{
    /**
     * @brief Bank client with credentials for card based authentication
     *
     * Stores the user personal data and the salted PIN hash used for
     * verification. The plain PIN is never stored by the interface
     */
    class User
    {
    public:
        /**
         * @brief Construct a new User object
         *
         * @param id Unique user id
         * @param fullName User full name
         * @param cardNumber Bank card number used for login
         * @param pinHash Hash of the user PIN
         * @param pinSalt Salt used to hash the PIN
         * @throws std::invalid_argument If any of the parameters is empty
         */
        explicit User(std::string id, std::string fullName, std::string cardNumber,
                      std::string pinHash, std::string pinSalt)
            : id_{std::move(id)}, fullName_{std::move(fullName)}, cardNumber_{std::move(cardNumber)},
              pinHash_{std::move(pinHash)}, pinSalt_{std::move(pinSalt)}
        {
            if (id_.empty())
                throw std::invalid_argument("User id must not be empty");
            if (fullName_.empty())
                throw std::invalid_argument("User fullName must not be empty");
            if (cardNumber_.empty())
                throw std::invalid_argument("User cardNumber must not be empty");
            if (pinHash_.empty())
                throw std::invalid_argument("User pinHash must not be empty");
            if (pinSalt_.empty())
                throw std::invalid_argument("User pinSalt must not be empty");
        }

        /**
         * @brief Returns the unique user id
         *
         * @return const std::string& User id
         */
        const std::string &id() const noexcept { return id_; }

        /**
         * @brief Returns the user full name
         *
         * @return const std::string& User full name
         */
        const std::string &fullName() const noexcept { return fullName_; }

        /**
         * @brief Returns the bank card number used for login
         *
         * @return const std::string& Card number
         */
        const std::string &cardNumber() const noexcept { return cardNumber_; }

        /**
         * @brief Returns the hash of the user PIN
         *
         * The plain PIN is never stored, only it salted hash
         *
         * @return const std::string& PIN hash
         */
        const std::string &pinHash() const noexcept { return pinHash_; }

        /**
         * @brief Returns the salt used to hash the PIN
         *
         * @return const std::string& PIN salt
         */
        const std::string &pinSalt() const noexcept { return pinSalt_; }

    private:
        std::string id_;         ///< Unique user Id
        std::string fullName_;   ///< User full name
        std::string cardNumber_; ///< Bank card number used for login
        std::string pinHash_;    ///< Hash of the users PIN
        std::string pinSalt_;    ///< Salt used to hash the PIN
    };
} // namespace atm::domain
