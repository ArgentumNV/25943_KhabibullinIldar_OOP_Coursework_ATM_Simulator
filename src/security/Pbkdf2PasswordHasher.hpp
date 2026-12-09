/**
 * @file Pbkdf2PasswordHasher.hpp
 * @brief PasswordHasher implementation based on PBKDF2-HMAC-SHA256
 */

#pragma once

#include "PasswordHasher.hpp"

namespace atm::security
{
    /**
     * @brief Hashes PINs with PBKDF2-HMAC-SHA256 using OpenSSL
     *
     * Uses a cryptographically secure random salt (RAND_bytes) and
     * constant-time hash comparison (CRYPTO_memcmp).
     */
    class Pbkdf2PasswordHasher final : public PasswordHasher
    {
    public:
        /**
         * @brief Generates a new random salt via RAND_bytes
         *
         * @return new random salt encoded as hex
         * @throws std::runtime_error If the random generator fails
         */
        std::string generateSalt() const override;

        /**
         * @brief Compute PBKDF2-HMAC-SHA256 of the PIN
         *
         * Uses fixed algorithm parameters: iteration count and derived
         * key length are constants of this class
         *
         * @param pin Plain PIN to hash
         * @param salt Salt to use
         * @return Derived key encoded as hex
         * @throws std::runtime_error If the key derivation fails
         */
        std::string hash(
            const std::string &pin,
            const std::string &salt) const override;

        /**
         * @brief Verifies a PIN against an expected hash in constant time
         *
         * @param pin Plain PIN to check
         * @param salt Salt the expected hash was computed with
         * @param expectedHash Hash to compare against
         * @return true if the recomputed hash matches, false otherwise
         */
        bool verify(
            const std::string &pin,
            const std::string &salt,
            const std::string &expectedHash) const override;
    };
} // namespace atm::security
