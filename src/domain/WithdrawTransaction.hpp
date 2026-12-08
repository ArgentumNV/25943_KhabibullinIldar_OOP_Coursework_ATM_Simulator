/**
 * @file WithdrawTransaction.hpp
 * @brief
 */

#pragma once

#include "Transaction.hpp"
#include <cstdint>

namespace atm::domain
{
    /**
     * @brief Type of the transaction which withdraw money from specified account
     */
    class WithdrawTransaction final : public Transaction
    {
    public:
        /**
         * @brief Construct a new Withdraw Transaction object
         *
         * @param amount of money in cents which will be withdrawn from account
         */
        explicit WithdrawTransaction(std::int64_t amount);

        /**
         * @brief Returns the transaction type
         *
         * @return TransactionType::Withdraw
         */
        TransactionType type() const noexcept override;

        /**
         * @brief Applies withdraw method in specified account
         *
         * @param acc Account from which money will be withdrawn
         * @return Result of Account::withdraw()
         */
        OperationResult apply(Account &acc) const override;
    };
} // namespace atm::domain
