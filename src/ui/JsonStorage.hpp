/**
 * @file JsonStorage.hpp
 * @brief JSON DB for BankData
 */

#pragma once

#include <QString>

#include "../domain/BankData.hpp"

namespace atm::ui::storage
{
    /**
     * @brief Saves users, accounts and the transaction journal to a JSON file
     *
     * @param bank Bank data to save
     * @param filePath Destination JSON file path
     * @return true on success, false if the file can not be written
     */
    bool save(const domain::BankData &bank, const QString &filePath);

    /**
     * @brief Loads users, accounts and the transaction journal from a JSON file
     * @param bank Bank data
     * @param filePath Source JSON file path
     * @return true if the file was loaded, false otherwise
     */
    bool load(domain::BankData &bank, const QString &filePath);
} // namespace atm::ui::storage
