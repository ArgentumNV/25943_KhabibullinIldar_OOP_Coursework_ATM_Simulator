#include "AuthService.hpp"

namespace
{
    constexpr const char *kAuthErrorMessage = "Invalid card number or PIN";
} // namespace

namespace atm::security
{
    AuthService::AuthService(domain::BankData &bankData, const PasswordHasher &hasher)
        : bankData_{bankData}, hasher_{hasher}
    {
    }

    domain::OperationResult AuthService::login(const std::string &cardNumber, const std::string &pin)
    {
        currentUser_ = nullptr;

        if (cardNumber.empty() || pin.empty())
            return domain::OperationResult::failure("Card number and PIN must not be empty");

        const domain::User *user = bankData_.findUserByCardNumber(cardNumber);
        if (user == nullptr)
            return domain::OperationResult::failure(kAuthErrorMessage);

        if (!hasher_.verify(pin, user->pinSalt(), user->pinHash()))
            return domain::OperationResult::failure(kAuthErrorMessage);

        currentUser_ = user;
        return domain::OperationResult::ok();
    }

    void AuthService::logout() noexcept
    {
        currentUser_ = nullptr;
    }

    const domain::User *AuthService::currentUser() const noexcept
    {
        return currentUser_;
    }
} // namespace atm::security
