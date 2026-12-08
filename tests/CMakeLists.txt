find_package(GTest QUIET)
if(NOT GTest_FOUND)
    include(FetchContent)
    FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
    )
    FetchContent_MakeAvailable(googletest)
endif()

add_executable(atm_tests
    AccountTests.cpp
    TransactionTests.cpp
    ${PROJECT_SOURCE_DIR}/src/domain/Account.cpp     
    ${PROJECT_SOURCE_DIR}/src/domain/Transaction.cpp
    ${PROJECT_SOURCE_DIR}/src/domain/DepositTransaction.cpp
    ${PROJECT_SOURCE_DIR}/src/domain/WithdrawTransaction.cpp
)

target_include_directories(atm_tests PRIVATE
    ${PROJECT_SOURCE_DIR}/src
)

target_link_libraries(atm_tests PRIVATE
    GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(atm_tests)