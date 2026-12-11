/**
 * @file MainWindow.hpp
 * @brief Main application window with login and account pages
 */

#pragma once

#include <QMainWindow>

#include <cstdint>
#include <memory>

#include "../domain/BankData.hpp"
#include "../security/AuthService.hpp"
#include "../services/ATMService.hpp"

class QStackedWidget;
class QLineEdit;
class QLabel;
class QComboBox;
class QListWidget;
class QWidget;

namespace atm::ui
{
    /**
     * @brief Main window of the ATM simulator
     *
     * Contains two pages in a QStackedWidget: login and account operations.
     * All money operations are done through ATMService
     */
    class MainWindow final : public QMainWindow
    {
        Q_OBJECT

    public:
        /**
         * @brief Construct a new MainWindow object
         *
         * @param bankData Bank storage with users and accounts, must outlive the window
         * @param authService Authentication service, must outlive the window
         * @param parent Parent widget
         */
        explicit MainWindow(domain::BankData &bankData, security::AuthService &authService,
                            QWidget *parent = nullptr);

    signals:
        /**
         * @brief Emitted after a successful deposit or withdrawal
         */
        void dataChanged();

    private:
        QWidget *createLoginPage();
        QWidget *createAccountPage();

        void handleLogin();
        void handleLogout();
        void handleAccountChanged(int index);
        void handleDeposit();
        void handleWithdraw();

        void updateBalance();
        void updateHistory();
        bool readAmountCents(std::int64_t &cents);

        domain::BankData &bankData_;             ///< Bank storage with users and accounts
        security::AuthService &authService_;     ///< Authentication service
        QStackedWidget *stackedWidget_{nullptr}; ///< Switches between login and account pages

        QLineEdit *cardNumberEdit_{nullptr}; ///< Card number input on the login page
        QLineEdit *pinEdit_{nullptr};        ///< PIN input on the login page
        QLabel *loginErrorLabel_{nullptr};   ///< Login error message

        QLabel *userNameLabel_{nullptr};         ///< Name of the logged-in user
        QComboBox *accountComboBox_{nullptr};    ///< Selector of the user's accounts
        QLabel *balanceLabel_{nullptr};          ///< Current account balance
        QLineEdit *amountEdit_{nullptr};         ///< Operation amount input in dollars
        QLabel *operationMessageLabel_{nullptr}; ///< Result of the last operation
        QListWidget *historyList_{nullptr};      ///< Transaction history of the account

        std::unique_ptr<services::ATMService> atmService_; ///< Service for the selected account
    };
} // namespace atm::ui
