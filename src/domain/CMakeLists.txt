add_library(atm_domain STATIC
    Account.cpp
    Transaction.cpp
    DepositTransaction.cpp
    WithdrawTransaction.cpp
    TransactionJournal.cpp
    BankData.cpp
)

target_include_directories(atm_domain PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
