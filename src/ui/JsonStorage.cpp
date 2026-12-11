#include "JsonStorage.hpp"

#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>

namespace atm::ui::storage
{
    bool save(const domain::BankData &bank, const QString &filePath)
    {
        QJsonArray users;
        for (const domain::User &user : bank.users())
        {
            users.append(QJsonObject{
                {QStringLiteral("id"), QString::fromStdString(user.id())},
                {QStringLiteral("fullName"), QString::fromStdString(user.fullName())},
                {QStringLiteral("cardNumber"), QString::fromStdString(user.cardNumber())},
                {QStringLiteral("pinHash"), QString::fromStdString(user.pinHash())},
                {QStringLiteral("pinSalt"), QString::fromStdString(user.pinSalt())},
            });
        }

        QJsonArray accounts;
        for (const domain::Account &account : bank.accounts())
        {
            accounts.append(QJsonObject{
                {QStringLiteral("id"), QString::fromStdString(account.id())},
                {QStringLiteral("ownerId"), QString::fromStdString(account.ownerId())},
                {QStringLiteral("balance"), static_cast<qint64>(account.balance())},
            });
        }

        QJsonArray journal;
        for (const domain::TransactionRecord &record : bank.journal().all())
        {
            journal.append(QJsonObject{
                {QStringLiteral("id"), QString::fromStdString(record.id())},
                {QStringLiteral("accountId"), QString::fromStdString(record.accountId())},
                {QStringLiteral("type"), record.type() == domain::TransactionType::Deposit
                                             ? QStringLiteral("Deposit")
                                             : QStringLiteral("Withdraw")},
                {QStringLiteral("amount"), static_cast<qint64>(record.amount())},
                {QStringLiteral("balanceAfter"), static_cast<qint64>(record.balanceAfter())},
                {QStringLiteral("timestamp"), QString::fromStdString(record.timestamp())},
            });
        }

        QJsonObject root{
            {QStringLiteral("users"), users},
            {QStringLiteral("accounts"), accounts},
            {QStringLiteral("journal"), journal},
        };

        QFile file(filePath);
        if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate))
            return false;

        file.write(QJsonDocument(root).toJson(QJsonDocument::Indented));
        return true;
    }

    bool load(domain::BankData &bank, const QString &filePath)
    {
        QFile file(filePath);
        if (!file.open(QIODevice::ReadOnly))
            return false;

        const QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
        if (!doc.isObject())
            return false;

        const QJsonObject root = doc.object();
        for (const QJsonValue &value : root.value(QStringLiteral("users")).toArray())
        {
            const QJsonObject obj = value.toObject();
            bank.addUser(domain::User{
                obj.value(QStringLiteral("id")).toString().toStdString(),
                obj.value(QStringLiteral("fullName")).toString().toStdString(),
                obj.value(QStringLiteral("cardNumber")).toString().toStdString(),
                obj.value(QStringLiteral("pinHash")).toString().toStdString(),
                obj.value(QStringLiteral("pinSalt")).toString().toStdString()});
        }

        for (const QJsonValue &value : root.value(QStringLiteral("accounts")).toArray())
        {
            const QJsonObject obj = value.toObject();
            bank.addAccount(domain::Account{
                obj.value(QStringLiteral("id")).toString().toStdString(),
                obj.value(QStringLiteral("ownerId")).toString().toStdString(),
                obj.value(QStringLiteral("balance")).toInteger()});
        }

        for (const QJsonValue &value : root.value(QStringLiteral("journal")).toArray())
        {
            const QJsonObject obj = value.toObject();
            const auto type = obj.value(QStringLiteral("type")).toString() == QStringLiteral("Deposit")
                                  ? domain::TransactionType::Deposit
                                  : domain::TransactionType::Withdraw;
            bank.journal().add(domain::TransactionRecord{
                obj.value(QStringLiteral("id")).toString().toStdString(),
                obj.value(QStringLiteral("accountId")).toString().toStdString(),
                type,
                obj.value(QStringLiteral("amount")).toInteger(),
                obj.value(QStringLiteral("balanceAfter")).toInteger(),
                obj.value(QStringLiteral("timestamp")).toString().toStdString()});
        }
        return true;
    }
} // namespace atm::ui::storage
