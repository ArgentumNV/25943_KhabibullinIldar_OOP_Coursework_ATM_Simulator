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

Using the helper script:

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

## Demo Accounts

| Card number | PIN | Accounts |
|---|---|---|
| `42760001` | `1234` | 1 account |
| `42760002` | `5678` | 2 accounts |

## Data Persistence

Users, accounts, balances and transaction history are saved to `build/bank_data.json` after every successful operation and on exit. On the next launch the app loads this file; demo data is created only if the file is missing. Delete `build/bank_data.json` to reset to the initial demo state.

## Running Tests

```bash
./build/tests/atm_tests
```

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
