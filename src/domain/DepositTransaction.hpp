/**
 * @file DepositTransaction.hpp
 * @brief Transactions that deposits money to account
 */

#pragma once

#include "Transaction.hpp"

namespace atm::domain
{
    /**
     * @brief Transction that deposits money to the account
     *
     */
    class DepositTransaction final : public Transaction
    {
    public:
        /**
         * @brief Construct a new Deposit Transaction object
         *
         * @param amount money to deposit in cents
         */
        explicit DepositTransaction(std::int64_t amount);

        /**
         * @brief Returns the transaction type
         *
         * @return TransactionType::Deposit
         */
        TransactionType type() const noexcept override;

        /**
         * @brief Applies deposit to an specified account
         *
         * @param acc Account to which money will be deposited
         * @return Result of Account::deposit()
         */
        OperationResult apply(Account &acc) const override;
    };
} // namespace atm::domain
