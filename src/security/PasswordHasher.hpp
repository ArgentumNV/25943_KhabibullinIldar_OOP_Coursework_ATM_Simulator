/**
 * @file PasswordHasher.hpp
 * @brief Abstract interface for PIN hashing and verification
 */

#pragma once

#include <string>

namespace atm::security
{
    /**
     * @brief Abstract hasher defining the contract for PIN hashing
     *
     * Concrete implementations choose the hashing algorithm
     * (e.g. PBKDF2-HMAC-SHA256). The hasher is stateless: it must not
     * store the PIN, the salt or the last computed hash
     */
    class PasswordHasher
    {
    public:
        /**
         * @brief Destroy the Password Hasher object
         *
         */
        virtual ~PasswordHasher() = default;

        /**
         * @brief Generates a new random salt
         *
         * Every call must produce a fresh salt from a cryptographically
         * secure random generator
         *
         * @return New salt in string representation (e.g. hex)
         */
        virtual std::string generateSalt() const = 0;

        /**
         * @brief Computes the hash of a PIN with the given salt
         *
         * The salt is passed in, never generated inside, so the same
         * PIN and salt always produce the same hash
         *
         * @param pin Plain PIN to hash
         * @param salt Salt to use
         * @return Hash in string representation (e.g. hex)
         */
        virtual std::string hash(
            const std::string &pin,
            const std::string &salt) const = 0;

        /**
         * @brief Checks whether the PIN matches the expected hash
         *
         * Recomputes the hash of the PIN with the given salt and compares
         * it with the expected hash. Implementations should compare in
         * constant time
         *
         * @param pin Plain PIN to check
         * @param salt Salt the expected hash was computed with
         * @param expectedHash Hash to compare against
         * @return true if the PIN matches, false otherwise
         */
        virtual bool verify(
            const std::string &pin,
            const std::string &salt,
            const std::string &expectedHash) const = 0;
    };
} // namespace atm::security
