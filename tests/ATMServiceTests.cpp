#include "../src/services/ATMService.hpp"
#include "../src/domain/Account.hpp"

#include <cstdint>
#include <limits>
#include <gtest/gtest.h>

TEST(ATMServiceTest, ReturnsInitialAccountBalance)
{
    atm::domain::Account acc{"ID1", 10000};
    atm::services::ATMService service{acc};

    EXPECT_EQ(service.balance(), 10000);
}

TEST(ATMServiceTest, DepositIncreasesBalance)
{
    atm::domain::Account acc{"ID1", 10000};
    atm::services::ATMService service{acc};

    const atm::domain::OperationResult res = service.deposit(2500);

    EXPECT_TRUE(res.isSuccess());
    EXPECT_EQ(acc.balance(), 12500);
    EXPECT_EQ(service.balance(), acc.balance());
}

TEST(ATMServiceTest, WithdrawDecreasesBalance)
{
    atm::domain::Account acc{"ID1", 10000};
    atm::services::ATMService service{acc};

    const atm::domain::OperationResult res = service.withdraw(4000);

    EXPECT_TRUE(res.isSuccess());
    EXPECT_EQ(acc.balance(), 6000);
}

TEST(ATMServiceTest, SupportsSequentialOperations)
{
    atm::domain::Account acc{"ID1", 10000};
    atm::services::ATMService service{acc};

    EXPECT_TRUE(service.deposit(5000).isSuccess());
    EXPECT_TRUE(service.withdraw(8000).isSuccess());
    EXPECT_TRUE(service.deposit(3000).isSuccess());

    EXPECT_EQ(service.balance(), 10000);
}

TEST(ATMServiceTest, WithdrawFailsWhenFundsAreInsufficient)
{
    atm::domain::Account acc{"ID1", 1000};
    atm::services::ATMService service{acc};

    const atm::domain::OperationResult res = service.withdraw(5000);

    EXPECT_FALSE(res.isSuccess());
    EXPECT_FALSE(res.message().empty());
    EXPECT_EQ(service.balance(), 1000);
}

TEST(ATMServiceTest, DepositRejectsNonPositiveAmount)
{
    atm::domain::Account acc{"ID1", 10000};
    atm::services::ATMService service{acc};

    EXPECT_FALSE(service.deposit(0).isSuccess());
    EXPECT_EQ(service.balance(), 10000);

    EXPECT_FALSE(service.deposit(-100).isSuccess());
    EXPECT_EQ(service.balance(), 10000);
}

TEST(ATMServiceTest, WithdrawRejectsNonPositiveAmount)
{
    atm::domain::Account acc{"ID1", 10000};
    atm::services::ATMService service{acc};

    EXPECT_FALSE(service.withdraw(0).isSuccess());
    EXPECT_EQ(service.balance(), 10000);

    EXPECT_FALSE(service.withdraw(-100).isSuccess());
    EXPECT_EQ(service.balance(), 10000);
}

TEST(ATMServiceTest, WithdrawAllowsSpendingEntireBalance)
{
    atm::domain::Account acc{"ID1", 10000};
    atm::services::ATMService service{acc};

    const atm::domain::OperationResult res = service.withdraw(10000);

    EXPECT_TRUE(res.isSuccess());
    EXPECT_EQ(service.balance(), 0);
}

TEST(ATMServiceTest, WithdrawRejectsAmountOneCentAboveBalance)
{
    atm::domain::Account acc{"ID1", 10000};
    atm::services::ATMService service{acc};

    const atm::domain::OperationResult res = service.withdraw(10001);

    EXPECT_FALSE(res.isSuccess());
    EXPECT_EQ(service.balance(), 10000);
}

TEST(ATMServiceTest, DepositFailsOnOverflow)
{
    atm::domain::Account acc{"ID1", 10};
    atm::services::ATMService service{acc};

    const atm::domain::OperationResult res = service.deposit(std::numeric_limits<std::int64_t>::max());

    EXPECT_FALSE(res.isSuccess());
    EXPECT_EQ(service.balance(), 10);
}

TEST(ATMServiceTest, ReflectsAccountChanges)
{
    atm::domain::Account acc{"ID1", 10000};
    atm::services::ATMService service{acc};

    acc.deposit(500);

    EXPECT_EQ(service.balance(), 10500);
}
