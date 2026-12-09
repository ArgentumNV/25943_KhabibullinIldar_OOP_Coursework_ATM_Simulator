#include "../src/domain/BankData.hpp"

#include <string>
#include <vector>
#include <gtest/gtest.h>

namespace
{
    atm::domain::User makeUser(std::string id, std::string cardNumber)
    {
        return atm::domain::User{std::move(id), "Ivan Petrov", std::move(cardNumber), "hash", "salt"};
    }
} // namespace

TEST(BankDataTest, AddUserSucceeds)
{
    atm::domain::BankData bank;

    const atm::domain::OperationResult res = bank.addUser(makeUser("U1", "4276000000000001"));

    EXPECT_TRUE(res.isSuccess());
    EXPECT_EQ(bank.userCount(), 1u);
}

TEST(BankDataTest, AddUserRejectsDuplicateId)
{
    atm::domain::BankData bank;
    ASSERT_TRUE(bank.addUser(makeUser("U1", "4276000000000001")).isSuccess());

    const atm::domain::OperationResult res = bank.addUser(makeUser("U1", "4276000000000002"));

    EXPECT_FALSE(res.isSuccess());
    EXPECT_FALSE(res.message().empty());
    EXPECT_EQ(bank.userCount(), 1u);
}

TEST(BankDataTest, AddUserRejectsDuplicateCardNumber)
{
    atm::domain::BankData bank;
    ASSERT_TRUE(bank.addUser(makeUser("U1", "4276000000000001")).isSuccess());

    const atm::domain::OperationResult res = bank.addUser(makeUser("U2", "4276000000000001"));

    EXPECT_FALSE(res.isSuccess());
    EXPECT_FALSE(res.message().empty());
    EXPECT_EQ(bank.userCount(), 1u);
}

TEST(BankDataTest, AddAccountSucceeds)
{
    atm::domain::BankData bank;
    ASSERT_TRUE(bank.addUser(makeUser("U1", "4276000000000001")).isSuccess());

    const atm::domain::OperationResult res = bank.addAccount(atm::domain::Account{"A1", "U1", 1000});

    EXPECT_TRUE(res.isSuccess());
    EXPECT_EQ(bank.accountCount(), 1u);
}

TEST(BankDataTest, AddAccountRejectsDuplicateId)
{
    atm::domain::BankData bank;
    ASSERT_TRUE(bank.addUser(makeUser("U1", "4276000000000001")).isSuccess());
    ASSERT_TRUE(bank.addAccount(atm::domain::Account{"A1", "U1", 1000}).isSuccess());

    const atm::domain::OperationResult res = bank.addAccount(atm::domain::Account{"A1", "U1", 2000});

    EXPECT_FALSE(res.isSuccess());
    EXPECT_EQ(bank.accountCount(), 1u);
}

TEST(BankDataTest, AddAccountRejectsUnknownOwner)
{
    atm::domain::BankData bank;
    ASSERT_TRUE(bank.addUser(makeUser("U1", "4276000000000001")).isSuccess());

    const atm::domain::OperationResult res = bank.addAccount(atm::domain::Account{"A1", "U999", 1000});

    EXPECT_FALSE(res.isSuccess());
    EXPECT_FALSE(res.message().empty());
    EXPECT_EQ(bank.accountCount(), 0u);
}

TEST(BankDataTest, FindUserByIdReturnsStoredUser)
{
    atm::domain::BankData bank;
    ASSERT_TRUE(bank.addUser(makeUser("U1", "4276000000000001")).isSuccess());

    const atm::domain::User *user = bank.findUserById("U1");

    ASSERT_NE(user, nullptr);
    EXPECT_EQ(user->id(), "U1");
    EXPECT_EQ(user->cardNumber(), "4276000000000001");
}

TEST(BankDataTest, FindUserByIdReturnsNullForUnknownId)
{
    atm::domain::BankData bank;
    ASSERT_TRUE(bank.addUser(makeUser("U1", "4276000000000001")).isSuccess());

    EXPECT_EQ(bank.findUserById("U999"), nullptr);
}

TEST(BankDataTest, FindUserByCardNumberReturnsStoredUser)
{
    atm::domain::BankData bank;
    ASSERT_TRUE(bank.addUser(makeUser("U1", "4276000000000001")).isSuccess());

    const atm::domain::User *user = bank.findUserByCardNumber("4276000000000001");

    ASSERT_NE(user, nullptr);
    EXPECT_EQ(user->id(), "U1");

    EXPECT_EQ(bank.findUserByCardNumber("4276000000000999"), nullptr);
}

TEST(BankDataTest, FindAccountByIdReturnsStoredAccount)
{
    atm::domain::BankData bank;
    ASSERT_TRUE(bank.addUser(makeUser("U1", "4276000000000001")).isSuccess());
    ASSERT_TRUE(bank.addAccount(atm::domain::Account{"A1", "U1", 1000}).isSuccess());

    atm::domain::Account *account = bank.findAccountById("A1");

    ASSERT_NE(account, nullptr);
    EXPECT_EQ(account->id(), "A1");
    EXPECT_EQ(account->balance(), 1000);

    account->deposit(500);
    EXPECT_EQ(bank.findAccountById("A1")->balance(), 1500);

    const atm::domain::BankData &constBank = bank;
    const atm::domain::Account *constAccount = constBank.findAccountById("A1");
    ASSERT_NE(constAccount, nullptr);
    EXPECT_EQ(constAccount->balance(), 1500);

    EXPECT_EQ(bank.findAccountById("A999"), nullptr);
}

TEST(BankDataTest, AccountsForUserReturnsOnlyOwnAccounts)
{
    atm::domain::BankData bank;
    ASSERT_TRUE(bank.addUser(makeUser("U1", "4276000000000001")).isSuccess());
    ASSERT_TRUE(bank.addUser(makeUser("U2", "4276000000000002")).isSuccess());
    ASSERT_TRUE(bank.addAccount(atm::domain::Account{"A1", "U1", 1000}).isSuccess());
    ASSERT_TRUE(bank.addAccount(atm::domain::Account{"A2", "U2", 2000}).isSuccess());
    ASSERT_TRUE(bank.addAccount(atm::domain::Account{"A3", "U1", 3000}).isSuccess());

    std::vector<atm::domain::Account *> u1Accounts = bank.accountsForUser("U1");
    ASSERT_EQ(u1Accounts.size(), 2u);
    for (const atm::domain::Account *account : u1Accounts)
        EXPECT_EQ(account->ownerId(), "U1");

    std::vector<atm::domain::Account *> u2Accounts = bank.accountsForUser("U2");
    ASSERT_EQ(u2Accounts.size(), 1u);
    EXPECT_EQ(u2Accounts[0]->id(), "A2");

    u1Accounts[0]->deposit(100);
    EXPECT_EQ(bank.findAccountById(u1Accounts[0]->id())->balance(), u1Accounts[0]->balance());
}

TEST(BankDataTest, AccountsForUserReturnsEmptyForUserWithoutAccounts)
{
    atm::domain::BankData bank;
    ASSERT_TRUE(bank.addUser(makeUser("U1", "4276000000000001")).isSuccess());

    EXPECT_TRUE(bank.accountsForUser("U1").empty());
    EXPECT_TRUE(bank.accountsForUser("U999").empty());
}

TEST(BankDataTest, JournalIsSharedAndAccessible)
{
    atm::domain::BankData bank;

    EXPECT_EQ(bank.journal().size(), 0u);

    bank.journal().add(atm::domain::TransactionRecord{"T1", "A1", atm::domain::TransactionType::Deposit,
                                                      1000, 11000, "2026-12-09T12:00:00"});

    const atm::domain::BankData &constBank = bank;
    EXPECT_EQ(constBank.journal().size(), 1u);
    EXPECT_EQ(constBank.journal().all()[0].id(), "T1");
}
