#include "../src/domain/TransactionJournal.hpp"
#include "../src/domain/TransactionRecord.hpp"

#include <cstdint>
#include <string>
#include <vector>
#include <gtest/gtest.h>

namespace
{
    atm::domain::TransactionRecord makeRecord(std::string id, std::string accountId,
                                              atm::domain::TransactionType type,
                                              std::int64_t amount, std::int64_t balanceAfter)
    {
        return atm::domain::TransactionRecord{std::move(id), std::move(accountId), type,
                                              amount, balanceAfter, "2026-12-09T12:00:00"};
    }
} // namespace

TEST(TransactionJournalTest, NewJournalIsEmpty)
{
    atm::domain::TransactionJournal journal;

    EXPECT_EQ(journal.size(), 0u);
    EXPECT_TRUE(journal.all().empty());
}

TEST(TransactionJournalTest, AddIncreasesSize)
{
    atm::domain::TransactionJournal journal;

    journal.add(makeRecord("T1", "A1", atm::domain::TransactionType::Deposit, 1000, 11000));
    EXPECT_EQ(journal.size(), 1u);

    journal.add(makeRecord("T2", "A1", atm::domain::TransactionType::Withdraw, 500, 10500));
    EXPECT_EQ(journal.size(), 2u);
}

TEST(TransactionJournalTest, AllReturnsAddedRecords)
{
    atm::domain::TransactionJournal journal;

    journal.add(makeRecord("T1", "A1", atm::domain::TransactionType::Deposit, 1000, 11000));
    journal.add(makeRecord("T2", "A2", atm::domain::TransactionType::Withdraw, 500, 9500));

    const std::vector<atm::domain::TransactionRecord> &records = journal.all();
    ASSERT_EQ(records.size(), 2u);
    EXPECT_EQ(records[0].id(), "T1");
    EXPECT_EQ(records[1].id(), "T2");
}

TEST(TransactionJournalTest, RecordFieldsAreNotModified)
{
    atm::domain::TransactionJournal journal;

    journal.add(makeRecord("T1", "A1", atm::domain::TransactionType::Deposit, 1000, 11000));
    journal.add(makeRecord("T2", "A1", atm::domain::TransactionType::Withdraw, 300, 10700));

    const atm::domain::TransactionRecord &rec = journal.all()[0];

    EXPECT_EQ(rec.id(), "T1");
    EXPECT_EQ(rec.accountId(), "A1");
    EXPECT_EQ(rec.type(), atm::domain::TransactionType::Deposit);
    EXPECT_EQ(rec.amount(), 1000);
    EXPECT_EQ(rec.balanceAfter(), 11000);
    EXPECT_EQ(rec.timestamp(), "2026-12-09T12:00:00");
}

TEST(TransactionJournalTest, AllowsZeroBalanceAfter)
{
    atm::domain::TransactionJournal journal;

    journal.add(makeRecord("T1", "A1", atm::domain::TransactionType::Withdraw, 10000, 0));

    ASSERT_EQ(journal.size(), 1u);
    EXPECT_EQ(journal.all()[0].balanceAfter(), 0);
}

TEST(TransactionJournalTest, ForAccountReturnsOnlyMatchingRecords)
{
    atm::domain::TransactionJournal journal;

    journal.add(makeRecord("T1", "A1", atm::domain::TransactionType::Deposit, 1000, 11000));
    journal.add(makeRecord("T2", "A2", atm::domain::TransactionType::Deposit, 2000, 12000));
    journal.add(makeRecord("T3", "A1", atm::domain::TransactionType::Withdraw, 500, 10500));

    const std::vector<atm::domain::TransactionRecord> records = journal.forAccount("A1");

    ASSERT_EQ(records.size(), 2u);
    EXPECT_EQ(records[0].id(), "T1");
    EXPECT_EQ(records[1].id(), "T3");
}

TEST(TransactionJournalTest, ForAccountReturnsEmptyForUnknownAccount)
{
    atm::domain::TransactionJournal journal;

    journal.add(makeRecord("T1", "A1", atm::domain::TransactionType::Deposit, 1000, 11000));

    EXPECT_TRUE(journal.forAccount("A999").empty());
}

TEST(TransactionJournalTest, RecordsOfDifferentAccountsAreNotMixed)
{
    atm::domain::TransactionJournal journal;

    journal.add(makeRecord("T1", "A1", atm::domain::TransactionType::Deposit, 1000, 11000));
    journal.add(makeRecord("T2", "A2", atm::domain::TransactionType::Deposit, 2000, 12000));
    journal.add(makeRecord("T3", "A1", atm::domain::TransactionType::Withdraw, 500, 10500));
    journal.add(makeRecord("T4", "A2", atm::domain::TransactionType::Withdraw, 700, 11300));

    const std::vector<atm::domain::TransactionRecord> a1Records = journal.forAccount("A1");
    const std::vector<atm::domain::TransactionRecord> a2Records = journal.forAccount("A2");

    ASSERT_EQ(a1Records.size(), 2u);
    EXPECT_EQ(a1Records[0].id(), "T1");
    EXPECT_EQ(a1Records[1].id(), "T3");
    for (const atm::domain::TransactionRecord &rec : a1Records)
        EXPECT_EQ(rec.accountId(), "A1");

    ASSERT_EQ(a2Records.size(), 2u);
    EXPECT_EQ(a2Records[0].id(), "T2");
    EXPECT_EQ(a2Records[1].id(), "T4");
    for (const atm::domain::TransactionRecord &rec : a2Records)
        EXPECT_EQ(rec.accountId(), "A2");

    EXPECT_EQ(journal.size(), 4u);
}
