#include "ATMService.hpp"
#include "../factories/DepositCreator.hpp"
#include "../factories/WithdrawCreator.hpp"
#include <atomic>
#include <chrono>
#include <cstdint>
#include <ctime>
#include <iomanip>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>

namespace
{
    std::string generateRecordId()
    {
        static std::atomic<std::uint64_t> counter{0};
        return "TXN-" + std::to_string(++counter);
    }

    std::string currentTimestamp()
    {
        const std::time_t now = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
        std::tm tm{};
        localtime_r(&now, &tm);
        std::ostringstream oss;
        oss << std::put_time(&tm, "%Y-%m-%dT%H:%M:%S");
        return oss.str();
    }
} // namespace

namespace atm::services
{
    ATMService::ATMService(domain::Account &account, domain::TransactionJournal &journal)
        : account_{account}, journal_{journal}
    {
    }

    std::int64_t ATMService::balance() const noexcept
    {
        return account_.balance();
    }

    domain::OperationResult ATMService::deposit(std::int64_t amount) const
    {
        factory::DepositCreator tr_creator{};

        return execute(tr_creator, amount);
    }

    domain::OperationResult ATMService::withdraw(std::int64_t amount) const
    {
        factory::WithdrawCreator tr_creator{};

        return execute(tr_creator, amount);
    }

    std::vector<domain::TransactionRecord> ATMService::history() const
    {
        return journal_.forAccount(account_.id());
    }

    domain::OperationResult ATMService::execute(const factory::TransactionCreator &creator, std::int64_t amount) const
    {
        std::unique_ptr<domain::Transaction> tr;
        try
        {
            tr = creator.create(amount);
        }
        catch (const std::invalid_argument &e)
        {
            return domain::OperationResult::failure(e.what());
        }

        if (tr == nullptr)
        {
            return domain::OperationResult::failure("Transaction creator returned null");
        }

        const domain::OperationResult result = tr->apply(account_);
        if (!result.isSuccess())
        {
            return result;
        }

        journal_.add(domain::TransactionRecord{
            generateRecordId(),
            account_.id(),
            tr->type(),
            tr->amount(),
            account_.balance(),
            currentTimestamp()});

        return result;
    }
} // namespace atm::services
