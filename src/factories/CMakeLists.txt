add_library(atm_factories STATIC
    DepositCreator.cpp
    WithdrawCreator.cpp
)

target_include_directories(atm_factories PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${PROJECT_SOURCE_DIR}/src/domain
)

target_link_libraries(atm_factories PUBLIC atm_domain)
