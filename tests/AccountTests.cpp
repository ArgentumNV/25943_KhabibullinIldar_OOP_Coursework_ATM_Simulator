#include "../src/domain/Account.hpp"

#include <stdexcept>
#include <gtest/gtest.h>

TEST(AccountTest, RejectsEmptyId)
{
    EXPECT_THROW((atm::domain::Account{"", 1000}), std::invalid_argument);
}

TEST(AccountTest, RejectsNegativeBalance)
{
    EXPECT_THROW((atm::domain::Account{"ID1", -42}), std::invalid_argument);
}
TEST(AccountTest, WithdrawFailsOnInsufficientFunds)
{
    atm::domain::Account acc{"A1", 100};
    atm::domain::OperationResult res = acc.withdraw(150);
    EXPECT_FALSE(res.isSuccess());
    EXPECT_EQ(acc.balance(), 100);
}

TEST(AccountTest, DepositOverflowRejected)
{
    atm::domain::Account acc{"ID1", 10};
    atm::domain::OperationResult res = acc.deposit(std::numeric_limits<std::int64_t>::max());
    EXPECT_FALSE(res.isSuccess());
    EXPECT_EQ(acc.balance(), 10);
}