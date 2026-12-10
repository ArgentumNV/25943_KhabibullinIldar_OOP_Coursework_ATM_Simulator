cmake_minimum_required(VERSION 3.16)

project(atm VERSION 0.0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)



add_subdirectory(src/domain)
add_subdirectory(src/factories)
add_subdirectory(src/services)
add_subdirectory(src/security)

find_package(Qt6 REQUIRED COMPONENTS Core Widgets)

add_executable(ATM
    src/main.cpp
)


target_link_libraries(ATM PRIVATE atm_domain Qt6::Widgets)

include(CTest)
# if (BUILD_TESTING)
    add_subdirectory(tests)
# endif()