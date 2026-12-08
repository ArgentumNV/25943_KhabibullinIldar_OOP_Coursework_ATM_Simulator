/**
 * @brief Result of the operation of the ATM
 */

#pragma once

#include <string>
#include <utility>

namespace atm::domain
{
    /**
     * Using as return value of the ATM operations
     */
    class OperationResult
    {
    public:
        /**
         * @brief Creates the success operation result
         *
         * @return OperationResult with success flag and empty string
         */
        static OperationResult ok() { return OperationResult{true, {}}; }

        /**
         * @brief Creates the failure operation result
         *
         * @param message
         * @return OperationResult with failure flag and message string
         */
        static OperationResult failure(std::string message) { return OperationResult{false, std::move(message)}; }

        /**
         * @brief Checks whether the operation was successful
         *
         * @return true if operation is success
         * @return false if operation is failure
         */
        bool isSuccess() const noexcept { return success_; }

        /**
         * @brief OperationResult message getter
         *
         * @return const std::string& with the message(empty if operation is successfull)
         */
        const std::string &message() const noexcept { return message_; }

    private:
        /**
         * @brief Construct a new Operation Result object
         *
         * @param success
         * @param message
         */
        OperationResult(bool success, std::string message)
            : success_{success}, message_{std::move(message)}
        {
        }

        bool success_;        ///< Operation result success flag
        std::string message_; ///< Message (empty if operation is successfull)
    };

} // namespace atm::domain