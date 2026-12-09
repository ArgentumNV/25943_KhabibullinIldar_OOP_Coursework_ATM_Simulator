#include "../src/domain/DepositTransaction.hpp"
#include "../src/domain/WithdrawTransaction.hpp"
#include "../src/domain/Account.hpp"

#include <cstdint>
#include <limits>
#include <stdexcept>
#include <gtest/gtest.h>

using atm::domain::Account;
using atm::domain::DepositTransaction;
using atm::domain::OperationResult;
using atm::domain::TransactionType;
using atm::domain::WithdrawTransaction;

TEST(TransactionTest, RejectsNonPositiveAmount)
{
    EXPECT_THROW(DepositTransaction{0}, std::invalid_argument);
    EXPECT_THROW(DepositTransaction{-100}, std::invalid_argument);
    EXPECT_THROW(WithdrawTransaction{0}, std::invalid_argument);
    EXPECT_THROW(WithdrawTransaction{-100}, std::invalid_argument);
}

TEST(TransactionTest, DepositAddsMoneyToAccount)
{
    Account acc{"ID1", "U1", 1000};
    DepositTransaction tx{250};

    EXPECT_EQ(tx.amount(), 250);
    EXPECT_EQ(tx.type(), TransactionType::Deposit);

    const OperationResult res = tx.apply(acc);
    EXPECT_TRUE(res.isSuccess());
    EXPECT_EQ(acc.balance(), 1250);
}

TEST(TransactionTest, WithdrawRemovesMoneyFromAccount)
{
    Account acc{"ID1", "U1", 1000};
    WithdrawTransaction tx{400};

    EXPECT_EQ(tx.amount(), 400);
    EXPECT_EQ(tx.type(), TransactionType::Withdraw);

    const OperationResult res = tx.apply(acc);
    EXPECT_TRUE(res.isSuccess());
    EXPECT_EQ(acc.balance(), 600);
}

TEST(TransactionTest, WithdrawFailsOnInsufficientFunds)
{
    Account acc{"ID1", "U1", 100};
    WithdrawTransaction tx{150};

    const OperationResult res = tx.apply(acc);
    EXPECT_FALSE(res.isSuccess());
    EXPECT_EQ(acc.balance(), 100);
}

TEST(TransactionTest, DepositOverflowRejected)
{
    Account acc{"ID1", "U1", 10};
    DepositTransaction tx{std::numeric_limits<std::int64_t>::max()};

    const OperationResult res = tx.apply(acc);
    EXPECT_FALSE(res.isSuccess());
    EXPECT_EQ(acc.balance(), 10);
}
