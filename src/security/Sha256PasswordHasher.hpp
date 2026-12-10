/**
 * @file Sha256PasswordHasher.hpp
 * @brief PasswordHasher implementation based on salted SHA-256 (Qt Core)
 */

#pragma once

#include "PasswordHasher.hpp"

namespace atm::security
{
    /**
     * @brief Hashes PINs with salted SHA-256 using Qt Core
     *
     * For educational use only: SHA-256 is fast and does not protect a short
     * PIN against brute force. Production systems should use a password
     * hashing function with configurable cost such as Argon2id or PBKDF2
     */
    class Sha256PasswordHasher final : public PasswordHasher
    {
    public:
        /**
         * @brief Generates a new random salt via QRandomGenerator::system()
         *
         * @return Fresh random salt encoded as hex
         */
        std::string generateSalt() const override;

        /**
         * @brief Computes SHA-256 of the salt and the PIN separated by ':'
         *
         * @param pin Plain PIN to hash
         * @param salt Salt to use
         * @return Hash encoded as hex
         */
        std::string hash(
            const std::string &pin,
            const std::string &salt) const override;

        /**
         * @brief Verifies a PIN by recomputing the salted hash
         *
         * @param pin Plain PIN to check
         * @param salt Salt the expected hash was computed with
         * @param expectedHash Hash to compare against
         * @return true if the hashes match, false otherwise
         */
        bool verify(
            const std::string &pin,
            const std::string &salt,
            const std::string &expectedHash) const override;
    };
} // namespace atm::security
