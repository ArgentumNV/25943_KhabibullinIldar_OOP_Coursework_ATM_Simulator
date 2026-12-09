#include "BankData.hpp"

#include <utility>

namespace atm::domain
{
    OperationResult BankData::addUser(User user)
    {
        if (findUserById(user.id()) != nullptr)
            return OperationResult::failure("User with this id already exists");

        if (findUserByCardNumber(user.cardNumber()) != nullptr)
            return OperationResult::failure("User with this card number already exists");

        users_.push_back(std::move(user));
        return OperationResult::ok();
    }

    OperationResult BankData::addAccount(Account account)
    {
        if (findAccountById(account.id()) != nullptr)
            return OperationResult::failure("Account with this id already exists");

        if (findUserById(account.ownerId()) == nullptr)
            return OperationResult::failure("Account owner does not exist");

        accounts_.push_back(std::move(account));
        return OperationResult::ok();
    }

    const User *BankData::findUserById(const std::string &id) const noexcept
    {
        for (const User &user : users_)
        {
            if (user.id() == id)
                return &user;
        }
        return nullptr;
    }

    const User *BankData::findUserByCardNumber(const std::string &cardNumber) const noexcept
    {
        for (const User &user : users_)
        {
            if (user.cardNumber() == cardNumber)
                return &user;
        }
        return nullptr;
    }

    Account *BankData::findAccountById(const std::string &id) noexcept
    {
        for (Account &account : accounts_)
        {
            if (account.id() == id)
                return &account;
        }
        return nullptr;
    }

    const Account *BankData::findAccountById(const std::string &id) const noexcept
    {
        for (const Account &account : accounts_)
        {
            if (account.id() == id)
                return &account;
        }
        return nullptr;
    }

    std::vector<Account *> BankData::accountsForUser(const std::string &userId)
    {
        std::vector<Account *> result;

        for (Account &account : accounts_)
        {
            if (account.ownerId() == userId)
                result.push_back(&account);
        }
        return result;
    }

    std::vector<const Account *> BankData::accountsForUser(const std::string &userId) const
    {
        std::vector<const Account *> result;

        for (const Account &account : accounts_)
        {
            if (account.ownerId() == userId)
                result.push_back(&account);
        }
        return result;
    }

    TransactionJournal &BankData::journal() noexcept
    {
        return journal_;
    }

    const TransactionJournal &BankData::journal() const noexcept
    {
        return journal_;
    }

    std::size_t BankData::userCount() const noexcept
    {
        return users_.size();
    }

    std::size_t BankData::accountCount() const noexcept
    {
        return accounts_.size();
    }

} // namespace atm::domain
