find_package(Qt6 REQUIRED COMPONENTS Core)

add_library(atm_security STATIC
    Sha256PasswordHasher.cpp
    AuthService.cpp
)

target_include_directories(atm_security PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(atm_security
    PRIVATE Qt6::Core
    PUBLIC atm_domain
)
