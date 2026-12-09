#include "../src/services/ATMService.hpp"
#include "../src/domain/Account.hpp"

#include <cstdint>
#include <limits>
#include <vector>
#include <gtest/gtest.h>

TEST(ATMServiceTest, ReturnsInitialAccountBalance)
{
    atm::domain::Account acc{"ID1", "U1", 10000};
    atm::domain::TransactionJournal journal;
    atm::services::ATMService service{acc, journal};

    EXPECT_EQ(service.balance(), 10000);
}

TEST(ATMServiceTest, DepositIncreasesBalance)
{
    atm::domain::Account acc{"ID1", "U1", 10000};
    atm::domain::TransactionJournal journal;
    atm::services::ATMService service{acc, journal};

    const atm::domain::OperationResult res = service.deposit(2500);

    EXPECT_TRUE(res.isSuccess());
    EXPECT_EQ(acc.balance(), 12500);
    EXPECT_EQ(service.balance(), acc.balance());
}

TEST(ATMServiceTest, WithdrawDecreasesBalance)
{
    atm::domain::Account acc{"ID1", "U1", 10000};
    atm::domain::TransactionJournal journal;
    atm::services::ATMService service{acc, journal};

    const atm::domain::OperationResult res = service.withdraw(4000);

    EXPECT_TRUE(res.isSuccess());
    EXPECT_EQ(acc.balance(), 6000);
}

TEST(ATMServiceTest, SupportsSequentialOperations)
{
    atm::domain::Account acc{"ID1", "U1", 10000};
    atm::domain::TransactionJournal journal;
    atm::services::ATMService service{acc, journal};

    EXPECT_TRUE(service.deposit(5000).isSuccess());
    EXPECT_TRUE(service.withdraw(8000).isSuccess());
    EXPECT_TRUE(service.deposit(3000).isSuccess());

    EXPECT_EQ(service.balance(), 10000);
}

TEST(ATMServiceTest, WithdrawFailsWhenFundsAreInsufficient)
{
    atm::domain::Account acc{"ID1", "U1", 1000};
    atm::domain::TransactionJournal journal;
    atm::services::ATMService service{acc, journal};

    const atm::domain::OperationResult res = service.withdraw(5000);

    EXPECT_FALSE(res.isSuccess());
    EXPECT_FALSE(res.message().empty());
    EXPECT_EQ(service.balance(), 1000);
}

TEST(ATMServiceTest, DepositRejectsNonPositiveAmount)
{
    atm::domain::Account acc{"ID1", "U1", 10000};
    atm::domain::TransactionJournal journal;
    atm::services::ATMService service{acc, journal};

    EXPECT_FALSE(service.deposit(0).isSuccess());
    EXPECT_EQ(service.balance(), 10000);

    EXPECT_FALSE(service.deposit(-100).isSuccess());
    EXPECT_EQ(service.balance(), 10000);
}

TEST(ATMServiceTest, WithdrawRejectsNonPositiveAmount)
{
    atm::domain::Account acc{"ID1", "U1", 10000};
    atm::domain::TransactionJournal journal;
    atm::services::ATMService service{acc, journal};

    EXPECT_FALSE(service.withdraw(0).isSuccess());
    EXPECT_EQ(service.balance(), 10000);

    EXPECT_FALSE(service.withdraw(-100).isSuccess());
    EXPECT_EQ(service.balance(), 10000);
}

TEST(ATMServiceTest, WithdrawAllowsSpendingEntireBalance)
{
    atm::domain::Account acc{"ID1", "U1", 10000};
    atm::domain::TransactionJournal journal;
    atm::services::ATMService service{acc, journal};

    const atm::domain::OperationResult res = service.withdraw(10000);

    EXPECT_TRUE(res.isSuccess());
    EXPECT_EQ(service.balance(), 0);
}

TEST(ATMServiceTest, WithdrawRejectsAmountOneCentAboveBalance)
{
    atm::domain::Account acc{"ID1", "U1", 10000};
    atm::domain::TransactionJournal journal;
    atm::services::ATMService service{acc, journal};

    const atm::domain::OperationResult res = service.withdraw(10001);

    EXPECT_FALSE(res.isSuccess());
    EXPECT_EQ(service.balance(), 10000);
}

TEST(ATMServiceTest, DepositFailsOnOverflow)
{
    atm::domain::Account acc{"ID1", "U1", 10};
    atm::domain::TransactionJournal journal;
    atm::services::ATMService service{acc, journal};

    const atm::domain::OperationResult res = service.deposit(std::numeric_limits<std::int64_t>::max());

    EXPECT_FALSE(res.isSuccess());
    EXPECT_EQ(service.balance(), 10);
}

TEST(ATMServiceTest, ReflectsAccountChanges)
{
    atm::domain::Account acc{"ID1", "U1", 10000};
    atm::domain::TransactionJournal journal;
    atm::services::ATMService service{acc, journal};

    acc.deposit(500);

    EXPECT_EQ(service.balance(), 10500);
}


TEST(ATMServiceTest, SuccessfulOperationsAreRecordedInJournal)
{
    atm::domain::Account acc{"ID1", "U1", 10000};
    atm::domain::TransactionJournal journal;
    atm::services::ATMService service{acc, journal};

    EXPECT_TRUE(service.deposit(2500).isSuccess());
    EXPECT_TRUE(service.withdraw(1000).isSuccess());

    const std::vector<atm::domain::TransactionRecord> history = service.history();
    ASSERT_EQ(history.size(), 2u);

    EXPECT_EQ(history[0].accountId(), "ID1");
    EXPECT_EQ(history[0].type(), atm::domain::TransactionType::Deposit);
    EXPECT_EQ(history[0].amount(), 2500);
    EXPECT_EQ(history[0].balanceAfter(), 12500);
    EXPECT_FALSE(history[0].id().empty());
    EXPECT_FALSE(history[0].timestamp().empty());

    EXPECT_EQ(history[1].accountId(), "ID1");
    EXPECT_EQ(history[1].type(), atm::domain::TransactionType::Withdraw);
    EXPECT_EQ(history[1].amount(), 1000);
    EXPECT_EQ(history[1].balanceAfter(), 11500);

    EXPECT_NE(history[0].id(), history[1].id());
}

TEST(ATMServiceTest, FailedOperationsAreNotRecordedInJournal)
{
    atm::domain::Account acc{"ID1", "U1", 1000};
    atm::domain::TransactionJournal journal;
    atm::services::ATMService service{acc, journal};

    EXPECT_FALSE(service.withdraw(5000).isSuccess());
    EXPECT_FALSE(service.deposit(-100).isSuccess());
    EXPECT_FALSE(service.withdraw(0).isSuccess());

    EXPECT_TRUE(service.history().empty());
    EXPECT_EQ(journal.size(), 0u);
}

TEST(ATMServiceTest, HistoryContainsOnlyOwnAccountRecords)
{
    atm::domain::Account acc1{"ID1", "U1", 10000};
    atm::domain::Account acc2{"ID2", "U2", 20000};
    atm::domain::TransactionJournal journal;
    atm::services::ATMService service1{acc1, journal};
    atm::services::ATMService service2{acc2, journal};

    EXPECT_TRUE(service1.deposit(1000).isSuccess());
    EXPECT_TRUE(service2.deposit(2000).isSuccess());
    EXPECT_TRUE(service1.withdraw(500).isSuccess());

    const std::vector<atm::domain::TransactionRecord> history1 = service1.history();
    const std::vector<atm::domain::TransactionRecord> history2 = service2.history();

    ASSERT_EQ(history1.size(), 2u);
    for (const atm::domain::TransactionRecord &rec : history1)
        EXPECT_EQ(rec.accountId(), "ID1");

    ASSERT_EQ(history2.size(), 1u);
    EXPECT_EQ(history2[0].accountId(), "ID2");
    EXPECT_EQ(history2[0].amount(), 2000);

    EXPECT_EQ(journal.size(), 3u);
}
