find_package(OpenSSL REQUIRED)

add_library(atm_security STATIC
    Pbkdf2PasswordHasher.cpp
    AuthService.cpp
)

target_include_directories(atm_security PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(atm_security PUBLIC OpenSSL::Crypto atm_domain)
