#include "Pbkdf2PasswordHasher.hpp"

#include <array>
#include <cstddef>
#include <stdexcept>

#include <openssl/crypto.h>
#include <openssl/evp.h>
#include <openssl/rand.h>

namespace
{
    constexpr int kSaltSizeBytes = 16;
    constexpr int kIterations = 100000;
    constexpr int kDerivedKeySizeBytes = 32;

    std::string toHex(const unsigned char *data, std::size_t size)
    {
        static constexpr char kHexDigits[] = "0123456789abcdef";

        std::string result;
        result.reserve(size * 2);
        for (std::size_t i = 0; i < size; ++i)
        {
            result.push_back(kHexDigits[data[i] >> 4]);
            result.push_back(kHexDigits[data[i] & 0x0F]);
        }
        return result;
    }
} // namespace

namespace atm::security
{
    std::string Pbkdf2PasswordHasher::generateSalt() const
    {
        std::array<unsigned char, kSaltSizeBytes> salt{};

        if (RAND_bytes(salt.data(), kSaltSizeBytes) != 1)
            throw std::runtime_error{"Failed to generate a random salt"};

        return toHex(salt.data(), salt.size());
    }

    std::string Pbkdf2PasswordHasher::hash(const std::string &pin, const std::string &salt) const
    {
        std::array<unsigned char, kDerivedKeySizeBytes> key{};

        const int status = PKCS5_PBKDF2_HMAC(
            pin.data(), static_cast<int>(pin.size()),
            reinterpret_cast<const unsigned char *>(salt.data()), static_cast<int>(salt.size()),
            kIterations, EVP_sha256(), kDerivedKeySizeBytes, key.data());

        if (status != 1)
            throw std::runtime_error{"Failed to compute the PBKDF2 hash"};

        return toHex(key.data(), key.size());
    }

    bool Pbkdf2PasswordHasher::verify(const std::string &pin, const std::string &salt,
                                      const std::string &expectedHash) const
    {
        const std::string actualHash = hash(pin, salt);

        if (actualHash.size() != expectedHash.size())
            return false;

        return CRYPTO_memcmp(actualHash.data(), expectedHash.data(), actualHash.size()) == 0;
    }
} // namespace atm::security
