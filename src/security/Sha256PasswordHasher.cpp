#include "Sha256PasswordHasher.hpp"

#include <QCryptographicHash>
#include <QRandomGenerator>

namespace atm::security
{
    std::string Sha256PasswordHasher::generateSalt() const
    {
        QByteArray rawSalt;
        rawSalt.reserve(16);

        for (int i = 0; i < 2; ++i)
        {
            const quint64 value = QRandomGenerator::system()->generate64();
            rawSalt.append(reinterpret_cast<const char *>(&value), sizeof(value));
        }
        return rawSalt.toHex().toStdString();
    }

    std::string Sha256PasswordHasher::hash(const std::string &pin, const std::string &salt) const
    {
        const QByteArray input = QByteArray::fromStdString(salt) + ':' + QByteArray::fromStdString(pin);
        return QCryptographicHash::hash(input, QCryptographicHash::Sha256).toHex().toStdString();
    }

    bool Sha256PasswordHasher::verify(const std::string &pin, const std::string &salt,
                                      const std::string &expectedHash) const
    {
        return hash(pin, salt) == expectedHash;
    }
} // namespace atm::security
