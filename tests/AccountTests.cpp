#include "../src/domain/Account.hpp"

#include <stdexcept>
#include <gtest/gtest.h>

TEST(AccountTest, RejectsEmptyId)
{
    EXPECT_THROW((atm::domain::Account{"", "U1", 1000}), std::invalid_argument);
}

TEST(AccountTest, RejectsNegativeBalance)
{
    EXPECT_THROW((atm::domain::Account{"ID1", "U1", -42}), std::invalid_argument);
}

TEST(AccountTest, RejectsEmptyOwnerId)
{
    EXPECT_THROW((atm::domain::Account{"ID1", "", 1000}), std::invalid_argument);
}

TEST(AccountTest, StoresOwnerId)
{
    atm::domain::Account acc{"ID1", "U1", 1000};

    EXPECT_EQ(acc.id(), "ID1");
    EXPECT_EQ(acc.ownerId(), "U1");
    EXPECT_EQ(acc.balance(), 1000);
}

TEST(AccountTest, BalanceDefaultsToZero)
{
    atm::domain::Account acc{"ID1", "U1"};

    EXPECT_EQ(acc.balance(), 0);
}

TEST(AccountTest, WithdrawFailsOnInsufficientFunds)
{
    atm::domain::Account acc{"A1", "U1", 100};
    atm::domain::OperationResult res = acc.withdraw(150);
    EXPECT_FALSE(res.isSuccess());
    EXPECT_EQ(acc.balance(), 100);
}

TEST(AccountTest, DepositOverflowRejected)
{
    atm::domain::Account acc{"ID1", "U1", 10};
    atm::domain::OperationResult res = acc.deposit(std::numeric_limits<std::int64_t>::max());
    EXPECT_FALSE(res.isSuccess());
    EXPECT_EQ(acc.balance(), 10);
}
