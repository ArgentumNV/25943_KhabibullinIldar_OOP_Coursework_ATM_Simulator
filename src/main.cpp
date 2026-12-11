#include <QApplication>
#include <QCoreApplication>

#include "domain/BankData.hpp"
#include "security/AuthService.hpp"
#include "security/Sha256PasswordHasher.hpp"
#include "ui/JsonStorage.hpp"
#include "ui/MainWindow.hpp"

namespace
{
    void addDemoUser(atm::domain::BankData &bank, const atm::security::PasswordHasher &hasher,
                     const std::string &id, const std::string &name, const std::string &card,
                     const std::string &pin)
    {
        const std::string salt = hasher.generateSalt();
        bank.addUser(atm::domain::User{id, name, card, hasher.hash(pin, salt), salt});
    }
} // namespace

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    atm::domain::BankData bankData;
    atm::security::Sha256PasswordHasher hasher;
    atm::security::AuthService authService{bankData, hasher};

    const QString storagePath = QCoreApplication::applicationDirPath() + QStringLiteral("/bank_data.json");
    if (!atm::ui::storage::load(bankData, storagePath))
    {
        addDemoUser(bankData, hasher, "U1", "Ivan Volkov", "42760001", "1234");
        bankData.addAccount(atm::domain::Account{"A1", "U1", 500000});

        addDemoUser(bankData, hasher, "U2", "Maria Smirnova", "42760002", "5678");
        bankData.addAccount(atm::domain::Account{"A2", "U2", 100000});
        bankData.addAccount(atm::domain::Account{"A3", "U2", 25050});

        atm::ui::storage::save(bankData, storagePath);
    }

    atm::ui::MainWindow window{bankData, authService};
    QObject::connect(&window, &atm::ui::MainWindow::dataChanged, &window, [&]()
                     { atm::ui::storage::save(bankData, storagePath); });
    window.show();

    const int exitCode = app.exec();
    atm::ui::storage::save(bankData, storagePath);
    return exitCode;
}
