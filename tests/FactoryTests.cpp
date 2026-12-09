#include "../src/factories/DepositCreator.hpp"
#include "../src/factories/WithdrawCreator.hpp"
#include "../src/domain/Account.hpp"
#include "../src/domain/DepositTransaction.hpp"
#include "../src/domain/WithdrawTransaction.hpp"

#include <cstdint>
#include <memory>
#include <stdexcept>
#include <gtest/gtest.h>

using atm::domain::Account;
using atm::domain::DepositTransaction;
using atm::domain::OperationResult;
using atm::domain::Transaction;
using atm::domain::TransactionType;
using atm::domain::WithdrawTransaction;
using atm::factory::DepositCreator;
using atm::factory::TransactionCreator;
using atm::factory::WithdrawCreator;

TEST(FactoryTest, DepositCreatorProducesDepositTransaction)
{
    const DepositCreator creator;
    const std::unique_ptr<Transaction> tx = creator.create(500);

    ASSERT_NE(tx, nullptr);
    EXPECT_EQ(tx->amount(), 500);
    EXPECT_EQ(tx->type(), TransactionType::Deposit);
    EXPECT_NE(dynamic_cast<DepositTransaction *>(tx.get()), nullptr);
}

TEST(FactoryTest, WithdrawCreatorProducesWithdrawTransaction)
{
    const WithdrawCreator creator;
    const std::unique_ptr<Transaction> tx = creator.create(700);

    ASSERT_NE(tx, nullptr);
    EXPECT_EQ(tx->amount(), 700);
    EXPECT_EQ(tx->type(), TransactionType::Withdraw);
    EXPECT_NE(dynamic_cast<WithdrawTransaction *>(tx.get()), nullptr);
}

TEST(FactoryTest, CreatedTransactionsRejectNonPositiveAmount)
{
    const DepositCreator depositCreator;
    const WithdrawCreator withdrawCreator;

    EXPECT_THROW(depositCreator.create(0), std::invalid_argument);
    EXPECT_THROW(depositCreator.create(-1), std::invalid_argument);
    EXPECT_THROW(withdrawCreator.create(0), std::invalid_argument);
    EXPECT_THROW(withdrawCreator.create(-1), std::invalid_argument);
}

TEST(FactoryTest, CreatedTransactionAppliesToAccount)
{
    const DepositCreator depositCreator;
    Account acc{"ID1", "U1", 1000};

    const OperationResult depositResult = depositCreator.create(250)->apply(acc);
    EXPECT_TRUE(depositResult.isSuccess());
    EXPECT_EQ(acc.balance(), 1250);

    const WithdrawCreator withdrawCreator;
    const OperationResult withdrawResult = withdrawCreator.create(250)->apply(acc);
    EXPECT_TRUE(withdrawResult.isSuccess());
    EXPECT_EQ(acc.balance(), 1000);
}

TEST(FactoryTest, CreatorIsUsableThroughAbstractInterface)
{
    const DepositCreator depositCreator;
    const WithdrawCreator withdrawCreator;

    const TransactionCreator &asCreator = depositCreator;
    const std::unique_ptr<Transaction> deposit = asCreator.create(100);
    ASSERT_NE(deposit, nullptr);
    EXPECT_EQ(deposit->type(), TransactionType::Deposit);

    const TransactionCreator *other = &withdrawCreator;
    const std::unique_ptr<Transaction> withdraw = other->create(100);
    ASSERT_NE(withdraw, nullptr);
    EXPECT_EQ(withdraw->type(), TransactionType::Withdraw);
}
