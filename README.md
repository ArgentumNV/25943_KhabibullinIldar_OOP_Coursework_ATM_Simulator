# ATM Simulator

Coursework on "Fundamentals of Object-Oriented Programming".

A C++17 desktop ATM simulator with a Qt 6 Widgets interface. Users log in with a card number and PIN, select one of their accounts, make deposits and withdrawals, and view the transaction history of the selected account.

## Features

- Authentication by card number and PIN (salted SHA-256 via Qt Core)
- Account selection and balance viewing
- Deposits and withdrawals with input validation
- Per-account transaction history stored in an in-memory journal

## Requirements

- CMake 3.16+
- C++17 compiler
- Qt 6 (Core and Widgets)

## Build and Run

### Ubuntu

Using the Ninja preset (CMake 3.21+):

```bash
cmake --preset ubuntu-release
cmake --build --preset ubuntu-release
./build/ubuntu-release/atm_app
```

Or using the helper script:

```bash
./run.bash
./build/atm_app
```

Or manually with CMake:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build
./build/atm_app
```

### Windows with Visual Studio 2022

Install Visual Studio 2022 with the **Desktop development with C++** workload and Qt 6 for **MSVC 2022 64-bit**. In a Visual Studio Developer PowerShell or Command Prompt, run the following commands. Replace the Qt path with the installed version:

```powershell
cmake --preset visual-studio-2022 -DQt6_DIR="C:/Qt/6.8.0/msvc2022_64/lib/cmake/Qt6"
cmake --build --preset visual-studio-2022-debug
.\build\windows-vs2022\Debug\atm_app.exe
```

You can also open `build/windows-vs2022/atm.sln` in Visual Studio, set `atm_app` as the startup project, and run it normally. The build automatically copies the required Qt DLLs next to the executable.

## Demo Accounts

| Card number | PIN | Accounts |
|---|---|---|
| `42760001` | `1234` | 1 account |
| `42760002` | `5678` | 2 accounts |

## Data Persistence

Users, accounts, balances and transaction history are saved to `bank_data.json` in the application directory after every successful operation and on exit. On the next launch the app loads this file; demo data is created only if the file is missing. Delete this file to reset to the initial demo state.

## Running Tests

```bash
ctest --preset ubuntu-release
```

For a Visual Studio Debug build on Windows:

```powershell
ctest --preset visual-studio-2022-debug
```

Alternatively, run `build/tests/atm_tests` directly for the legacy single-directory build.

Tests cover the domain model, transaction factories, services, authentication, journal, and account storage. They use GoogleTest and do not depend on the Qt GUI.

## Project Structure

```text
src/
├── main.cpp       # Entry point and demo data
├── domain/        # Accounts, users, transactions, journal, bank storage
├── factories/     # Transaction creators (Factory Method)
├── services/      # ATMService: deposit/withdraw operations
├── security/      # PasswordHasher interface, SHA-256 hasher, AuthService
└── ui/            # Qt Widgets main window and JSON storage
tests/             # GoogleTest unit and integration tests
```
