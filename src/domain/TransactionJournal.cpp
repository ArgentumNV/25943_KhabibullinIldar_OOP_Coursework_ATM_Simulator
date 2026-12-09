#include "TransactionJournal.hpp"

namespace atm::domain
{
    void TransactionJournal::add(TransactionRecord record)
    {
        records_.push_back(std::move(record));
    }

    const std::vector<TransactionRecord> &TransactionJournal::all() const noexcept
    {
        return records_;
    }

    std::vector<TransactionRecord> TransactionJournal::forAccount(const std::string &accountId) const
    {
        std::vector<TransactionRecord> recs{};

        for (const TransactionRecord &rec : records_)
        {
            if (rec.accountId() == accountId)
                recs.push_back(rec);
        }

        return recs;
    }

    std::size_t TransactionJournal::size() const noexcept
    {
        return records_.size();
    }

} // namespace atm::domain
