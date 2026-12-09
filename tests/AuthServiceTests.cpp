#include "../src/security/AuthService.hpp"
#include "../src/security/PasswordHasher.hpp"
#include "../src/domain/BankData.hpp"

#include <string>
#include <vector>
#include <gtest/gtest.h>

namespace
{
    /**
     * @brief Deterministic hasher for tests
     */
    class FakeHasher final : public atm::security::PasswordHasher
    {
    public:
        std::string generateSalt() const override { return "fixed-salt"; }

        std::string hash(const std::string &pin, const std::string &salt) const override
        {
            return "hashed:" + salt + ":" + pin;
        }

        bool verify(const std::string &pin, const std::string &salt,
                    const std::string &expectedHash) const override
        {
            return hash(pin, salt) == expectedHash;
        }
    };
} // namespace

class AuthServiceTest : public ::testing::Test
{
protected:
    void SetUp() override
    {
        ASSERT_TRUE(bank_.addUser(atm::domain::User{"U1", "Name Surname", kCardNumber,
                                                    hasher_.hash(kPin, kSalt), kSalt})
                        .isSuccess());
        ASSERT_TRUE(bank_.addAccount(atm::domain::Account{"A1", "U1", 10000}).isSuccess());
    }

    static constexpr const char *kCardNumber = "4276000000000001";
    static constexpr const char *kPin = "1234";
    static constexpr const char *kSalt = "fixed-salt";

    FakeHasher hasher_;
    atm::domain::BankData bank_;
    atm::security::AuthService auth_{bank_, hasher_};
};

TEST_F(AuthServiceTest, CorrectCardAndPinSucceeds)
{
    const atm::domain::OperationResult res = auth_.login(kCardNumber, kPin);

    EXPECT_TRUE(res.isSuccess());
    ASSERT_NE(auth_.currentUser(), nullptr);
    EXPECT_EQ(auth_.currentUser()->id(), "U1");
}

TEST_F(AuthServiceTest, UnknownCardFails)
{
    const atm::domain::OperationResult res = auth_.login("4276000000000999", kPin);

    EXPECT_FALSE(res.isSuccess());
    EXPECT_FALSE(res.message().empty());
    EXPECT_EQ(auth_.currentUser(), nullptr);
}

TEST_F(AuthServiceTest, WrongPinFails)
{
    const atm::domain::OperationResult res = auth_.login(kCardNumber, "0000");

    EXPECT_FALSE(res.isSuccess());
    EXPECT_FALSE(res.message().empty());
    EXPECT_EQ(auth_.currentUser(), nullptr);
}

TEST_F(AuthServiceTest, EmptyInputsFail)
{
    EXPECT_FALSE(auth_.login("", kPin).isSuccess());
    EXPECT_FALSE(auth_.login(kCardNumber, "").isSuccess());
    EXPECT_FALSE(auth_.login("", "").isSuccess());
    EXPECT_EQ(auth_.currentUser(), nullptr);
}

TEST_F(AuthServiceTest, ErrorMessagesDoNotRevealCause)
{
    const std::string unknownCardMessage = auth_.login("4276000000000999", kPin).message();
    const std::string wrongPinMessage = auth_.login(kCardNumber, "0000").message();

    EXPECT_EQ(unknownCardMessage, wrongPinMessage);
}

TEST_F(AuthServiceTest, AccountsAccessibleAfterLogin)
{
    ASSERT_TRUE(auth_.login(kCardNumber, kPin).isSuccess());

    const std::vector<atm::domain::Account *> accounts =
        bank_.accountsForUser(auth_.currentUser()->id());

    ASSERT_EQ(accounts.size(), 1u);
    EXPECT_EQ(accounts[0]->id(), "A1");
    EXPECT_EQ(accounts[0]->balance(), 10000);
}
