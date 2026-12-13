find_package(GTest QUIET)
if(NOT GTest_FOUND)
    include(FetchContent)
    if(MSVC)
        set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    endif()
    FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
    )
    FetchContent_MakeAvailable(googletest)
endif()

add_executable(atm_tests
    AccountTests.cpp
    TransactionTests.cpp
    FactoryTests.cpp
    ATMServiceTests.cpp
    TransactionJournalTests.cpp
    UserTests.cpp
    BankDataTests.cpp
    AuthServiceTests.cpp
)

target_include_directories(atm_tests PRIVATE
    ${PROJECT_SOURCE_DIR}/src
)

target_link_libraries(atm_tests PRIVATE
    atm_services
    atm_factories
    atm_domain
    atm_security
    GTest::gtest_main
)

atm_deploy_qt(atm_tests)

include(GoogleTest)
gtest_discover_tests(atm_tests)
