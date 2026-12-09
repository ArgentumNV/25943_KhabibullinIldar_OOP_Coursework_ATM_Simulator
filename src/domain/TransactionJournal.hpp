/**
 * @file TransactionJournal.hpp
 * @brief Collection of completed transaction records
 */

#pragma once

#include "TransactionRecord.hpp"
#include <vector>

namespace atm::domain
{
    /**
     * @brief Stores transaction records and provides account-based queries
     *
     * Records are kept in insertion order. The journal does not execute
     * transactions or modify account balances
     */
    class TransactionJournal
    {
    public:
        /**
         * @brief Appends a completed transaction record to journal
         *
         * The caller is responsible for the validity and uniqueness of the record ID
         *
         * @param record Record to append
         */
        void add(TransactionRecord record);

        /**
         * @brief Returns all records in insertion order
         *
         * The returned reference remains valid only while the journal exists
         * and its underlying storage is not modified.
         *
         * @return Constant reference to the record collection
         */
        const std::vector<TransactionRecord> &all() const noexcept;

        /**
         * @brief Returns records associated with the specified account
         *
         * @param accountId Account identifier to filter by
         * @return New vector containing matching records
         */
        std::vector<TransactionRecord> forAccount(const std::string &accountId) const;

        /**
         * @brief Returns the number of stored records
         *
         * @return Number of transaction records
         */
        std::size_t size() const noexcept;

    private:
        std::vector<TransactionRecord> records_; ///< Composition: vector of completed transactions
    };

} // namespace atm::domain
