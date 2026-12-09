add_library(atm_services STATIC
    ATMService.cpp
)

target_include_directories(atm_services PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/src/domain
    ${CMAKE_CURRENT_SOURCE_DIR}/src/factories
)

target_link_libraries(atm_services PUBLIC atm_domain atm_factories)