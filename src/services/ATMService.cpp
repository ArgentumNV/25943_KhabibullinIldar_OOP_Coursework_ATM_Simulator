#include "ATMService.hpp"
#include "../factories/DepositCreator.hpp"
#include "../factories/WithdrawCreator.hpp"
#include <memory>
#include <stdexcept>

namespace atm::services
{
    ATMService::ATMService(domain::Account &account)
        : account_{account}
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

    domain::OperationResult ATMService::execute(const factory::TransactionCreator &creator, std::int64_t amount) const
    {
        try
        {
            std::unique_ptr<domain::Transaction> tr = creator.create(amount);
            return tr->apply(account_);
        }
        catch (const std::invalid_argument &e)
        {
            return domain::OperationResult::failure(e.what());
        }
    }
} // namespace atm::services
