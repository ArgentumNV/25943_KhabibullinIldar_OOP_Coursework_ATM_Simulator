#include "MainWindow.hpp"

#include <QComboBox>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QPushButton>
#include <QStackedWidget>
#include <QVBoxLayout>

#include <limits>

namespace
{
    QString formatMoney(std::int64_t cents)
    {
        const qint64 absCents = cents < 0 ? -cents : cents;
        QString sign = cents < 0 ? QStringLiteral("-") : QString{};
        return QStringLiteral("$") + sign + QString::number(absCents / 100) + QStringLiteral(".") +
               QStringLiteral("%1").arg(absCents % 100, 2, 10, QChar('0'));
    }
} // namespace

namespace atm::ui
{
    MainWindow::MainWindow(domain::BankData &bankData, security::AuthService &authService, QWidget *parent)
        : QMainWindow(parent), bankData_{bankData}, authService_{authService}
    {
        setWindowTitle(QStringLiteral("ATM Simulator"));
        resize(460, 520);

        stackedWidget_ = new QStackedWidget(this);
        stackedWidget_->addWidget(createLoginPage());
        stackedWidget_->addWidget(createAccountPage());
        setCentralWidget(stackedWidget_);
    }

    QWidget *MainWindow::createLoginPage()
    {
        auto *page = new QWidget(this);
        auto *layout = new QVBoxLayout(page);

        cardNumberEdit_ = new QLineEdit(page);
        cardNumberEdit_->setObjectName(QStringLiteral("cardNumberEdit"));
        cardNumberEdit_->setPlaceholderText(QStringLiteral("42760001"));
        cardNumberEdit_->setMaxLength(19);

        pinEdit_ = new QLineEdit(page);
        pinEdit_->setObjectName(QStringLiteral("pinEdit"));
        pinEdit_->setEchoMode(QLineEdit::Password);
        pinEdit_->setMaxLength(8);

        auto *loginButton = new QPushButton(QStringLiteral("Log in"), page);
        loginButton->setObjectName(QStringLiteral("loginButton"));

        loginErrorLabel_ = new QLabel(page);
        loginErrorLabel_->setObjectName(QStringLiteral("loginErrorLabel"));
        loginErrorLabel_->setStyleSheet(QStringLiteral("color: #c0392b;"));
        loginErrorLabel_->setWordWrap(true);

        auto *form = new QFormLayout;
        form->addRow(QStringLiteral("Card number:"), cardNumberEdit_);
        form->addRow(QStringLiteral("PIN:"), pinEdit_);

        auto *hint = new QLabel(QStringLiteral("Demo: 42760001 / 1234\nor 42760002 / 5678"), page);
        hint->setStyleSheet(QStringLiteral("color: gray;"));

        layout->addStretch();
        layout->addLayout(form);
        layout->addWidget(loginButton);
        layout->addWidget(loginErrorLabel_);
        layout->addWidget(hint);
        layout->addStretch();

        connect(loginButton, &QPushButton::clicked, this, &MainWindow::handleLogin);
        return page;
    }

    QWidget *MainWindow::createAccountPage()
    {
        auto *page = new QWidget(this);
        auto *layout = new QVBoxLayout(page);

        userNameLabel_ = new QLabel(page);
        userNameLabel_->setObjectName(QStringLiteral("userNameLabel"));

        accountComboBox_ = new QComboBox(page);
        accountComboBox_->setObjectName(QStringLiteral("accountComboBox"));

        balanceLabel_ = new QLabel(page);
        balanceLabel_->setObjectName(QStringLiteral("balanceLabel"));

        amountEdit_ = new QLineEdit(page);
        amountEdit_->setObjectName(QStringLiteral("amountEdit"));
        amountEdit_->setPlaceholderText(QStringLiteral("Amount in dollars, e.g. 100.50"));

        auto *depositButton = new QPushButton(QStringLiteral("Deposit"), page);
        depositButton->setObjectName(QStringLiteral("depositButton"));
        auto *withdrawButton = new QPushButton(QStringLiteral("Withdraw"), page);
        withdrawButton->setObjectName(QStringLiteral("withdrawButton"));

        auto *buttonsLayout = new QHBoxLayout;
        buttonsLayout->addWidget(depositButton);
        buttonsLayout->addWidget(withdrawButton);

        operationMessageLabel_ = new QLabel(page);
        operationMessageLabel_->setObjectName(QStringLiteral("operationMessageLabel"));
        operationMessageLabel_->setWordWrap(true);

        historyList_ = new QListWidget(page);
        historyList_->setObjectName(QStringLiteral("historyList"));

        auto *logoutButton = new QPushButton(QStringLiteral("Log out"), page);
        logoutButton->setObjectName(QStringLiteral("logoutButton"));

        layout->addWidget(userNameLabel_);
        layout->addWidget(new QLabel(QStringLiteral("Account:"), page));
        layout->addWidget(accountComboBox_);
        layout->addWidget(balanceLabel_);
        layout->addWidget(amountEdit_);
        layout->addLayout(buttonsLayout);
        layout->addWidget(operationMessageLabel_);
        layout->addWidget(new QLabel(QStringLiteral("Transaction history:"), page));
        layout->addWidget(historyList_);
        layout->addWidget(logoutButton);

        connect(accountComboBox_, &QComboBox::currentIndexChanged, this, &MainWindow::handleAccountChanged);
        connect(depositButton, &QPushButton::clicked, this, &MainWindow::handleDeposit);
        connect(withdrawButton, &QPushButton::clicked, this, &MainWindow::handleWithdraw);
        connect(logoutButton, &QPushButton::clicked, this, &MainWindow::handleLogout);
        return page;
    }

    void MainWindow::handleLogin()
    {
        loginErrorLabel_->clear();

        const std::string cardNumber = cardNumberEdit_->text().trimmed().toStdString();
        const std::string pin = pinEdit_->text().toStdString();
        const domain::OperationResult result = authService_.login(cardNumber, pin);

        if (!result.isSuccess())
        {
            loginErrorLabel_->setText(QString::fromStdString(result.message()));
            return;
        }

        const domain::User *user = authService_.currentUser();
        userNameLabel_->setText(QString::fromStdString(user->fullName()));

        accountComboBox_->blockSignals(true);
        accountComboBox_->clear();
        for (const domain::Account *account : bankData_.accountsForUser(user->id()))
        {
            accountComboBox_->addItem(QStringLiteral("Account ") + QString::fromStdString(account->id()),
                                      QString::fromStdString(account->id()));
        }
        accountComboBox_->blockSignals(false);

        if (accountComboBox_->count() == 0)
        {
            handleLogout();
            loginErrorLabel_->setText(QStringLiteral("This user has no available accounts"));
            return;
        }

        pinEdit_->clear();
        operationMessageLabel_->clear();
        amountEdit_->clear();
        handleAccountChanged(accountComboBox_->currentIndex());
        stackedWidget_->setCurrentIndex(1);
    }

    void MainWindow::handleLogout()
    {
        authService_.logout();
        atmService_.reset();

        pinEdit_->clear();
        cardNumberEdit_->clear();
        loginErrorLabel_->clear();
        amountEdit_->clear();
        operationMessageLabel_->clear();
        historyList_->clear();
        accountComboBox_->clear();
        balanceLabel_->clear();
        stackedWidget_->setCurrentIndex(0);
    }

    void MainWindow::handleAccountChanged(int index)
    {
        if (index < 0)
        {
            atmService_.reset();
            balanceLabel_->clear();
            historyList_->clear();
            return;
        }

        const std::string accountId = accountComboBox_->itemData(index).toString().toStdString();
        domain::Account *account = bankData_.findAccountById(accountId);
        if (account == nullptr)
        {
            atmService_.reset();
            balanceLabel_->clear();
            historyList_->clear();
            return;
        }

        atmService_ = std::make_unique<services::ATMService>(*account, bankData_.journal());
        operationMessageLabel_->clear();
        amountEdit_->clear();
        updateBalance();
        updateHistory();
    }

    void MainWindow::handleDeposit()
    {
        std::int64_t cents = 0;
        if (!atmService_ || !readAmountCents(cents))
            return;

        const domain::OperationResult result = atmService_->deposit(cents);
        operationMessageLabel_->setText(result.isSuccess()
                                            ? QStringLiteral("Deposit successful")
                                            : QString::fromStdString(result.message()));
        amountEdit_->clear();
        updateBalance();
        updateHistory();
        if (result.isSuccess())
            emit dataChanged();
    }

    void MainWindow::handleWithdraw()
    {
        std::int64_t cents = 0;
        if (!atmService_ || !readAmountCents(cents))
            return;

        const domain::OperationResult result = atmService_->withdraw(cents);
        operationMessageLabel_->setText(result.isSuccess()
                                            ? QStringLiteral("Withdrawal successful")
                                            : QString::fromStdString(result.message()));
        amountEdit_->clear();
        updateBalance();
        updateHistory();
        if (result.isSuccess())
            emit dataChanged();
    }

    void MainWindow::updateBalance()
    {
        if (atmService_)
            balanceLabel_->setText(QStringLiteral("Balance: ") + formatMoney(atmService_->balance()));
    }

    void MainWindow::updateHistory()
    {
        historyList_->clear();
        if (!atmService_)
            return;

        for (const domain::TransactionRecord &record : atmService_->history())
        {
            const QString operation = record.type() == domain::TransactionType::Deposit
                                          ? QStringLiteral("Deposit")
                                          : QStringLiteral("Withdraw");
            const QString text = QStringLiteral("%1 | %2: %3, balance %4")
                                     .arg(QString::fromStdString(record.timestamp()))
                                     .arg(operation, formatMoney(record.amount()),
                                          formatMoney(record.balanceAfter()));
            historyList_->addItem(text);
        }
    }

    bool MainWindow::readAmountCents(std::int64_t &cents)
    {
        QString text = amountEdit_->text().trimmed();
        text.replace(',', '.');

        const qsizetype dotPos = text.indexOf('.');
        const QString dollarsPart = dotPos >= 0 ? text.left(dotPos) : text;
        const QString centsPart = dotPos >= 0 ? text.mid(dotPos + 1) : QString{};

        auto isDigits = [](const QString &part)
        {
            for (const QChar c : part)
            {
                if (!c.isDigit())
                    return false;
            }
            return true;
        };

        if (dollarsPart.isEmpty() || !isDigits(dollarsPart) ||
            centsPart.size() > 2 || (dotPos >= 0 && !isDigits(centsPart)))
        {
            operationMessageLabel_->setText(
                QStringLiteral("Enter a valid amount: digits only, up to two decimal places"));
            return false;
        }

        bool ok = false;
        const qint64 dollars = dollarsPart.toLongLong(&ok);
        if (!ok)
        {
            operationMessageLabel_->setText(QStringLiteral("The amount is too high"));
            return false;
        }

        qint64 fractionalCents = 0;
        if (!centsPart.isEmpty())
        {
            fractionalCents = centsPart.toLongLong(&ok);
            if (centsPart.size() == 1)
                fractionalCents *= 10;
        }

        constexpr qint64 kMaxDollars = (std::numeric_limits<qint64>::max() - 99) / 100;
        if (dollars > kMaxDollars)
        {
            operationMessageLabel_->setText(QStringLiteral("The amount is too high"));
            return false;
        }

        cents = dollars * 100 + fractionalCents;
        if (cents == 0)
        {
            operationMessageLabel_->setText(QStringLiteral("Enter positive amount"));
            return false;
        }
        return true;
    }
} // namespace atm::ui
