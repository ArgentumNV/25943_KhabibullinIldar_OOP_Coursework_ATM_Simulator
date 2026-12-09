#include "../src/domain/User.hpp"

#include <stdexcept>
#include <gtest/gtest.h>

TEST(UserTest, ConstructorStoresProvidedValues)
{
    const atm::domain::User user{"U1", "Name Surname", "4276123456789012",
                                 "a94a8fe5ccb19ba61c4c0873d391e987", "somesalt123"};

    EXPECT_EQ(user.id(), "U1");
    EXPECT_EQ(user.fullName(), "Name Surname");
    EXPECT_EQ(user.cardNumber(), "4276123456789012");
    EXPECT_EQ(user.pinHash(), "a94a8fe5ccb19ba61c4c0873d391e987");
    EXPECT_EQ(user.pinSalt(), "somesalt123");
}

TEST(UserTest, GettersReturnStoredValues)
{
    const atm::domain::User user{"U1", "Name Surname", "4276123456789012",
                                 "a94a8fe5ccb19ba61c4c0873d391e987", "somesalt123"};

    EXPECT_EQ(user.id(), user.id());
    EXPECT_EQ(user.fullName(), user.fullName());
    EXPECT_EQ(user.cardNumber(), user.cardNumber());
    EXPECT_EQ(user.pinHash(), user.pinHash());
    EXPECT_EQ(user.pinSalt(), user.pinSalt());

    const atm::domain::User copy = user;
    EXPECT_EQ(copy.id(), user.id());
    EXPECT_EQ(copy.fullName(), user.fullName());
    EXPECT_EQ(copy.cardNumber(), user.cardNumber());
    EXPECT_EQ(copy.pinHash(), user.pinHash());
    EXPECT_EQ(copy.pinSalt(), user.pinSalt());
}

TEST(UserTest, RejectsEmptyId)
{
    EXPECT_THROW(atm::domain::User("", "Name Surname", "4276123456789012", "hash", "salt"),
                 std::invalid_argument);
}

TEST(UserTest, RejectsEmptyFullName)
{
    EXPECT_THROW(atm::domain::User("U1", "", "4276123456789012", "hash", "salt"),
                 std::invalid_argument);
}

TEST(UserTest, RejectsEmptyCardNumber)
{
    EXPECT_THROW(atm::domain::User("U1", "Name Surname", "", "hash", "salt"),
                 std::invalid_argument);
}

TEST(UserTest, RejectsEmptyPinHash)
{
    EXPECT_THROW(atm::domain::User("U1", "Name Surname", "4276123456789012", "", "salt"),
                 std::invalid_argument);
}

TEST(UserTest, RejectsEmptyPinSalt)
{
    EXPECT_THROW(atm::domain::User("U1", "Name Surname", "4276123456789012", "hash", ""),
                 std::invalid_argument);
}
