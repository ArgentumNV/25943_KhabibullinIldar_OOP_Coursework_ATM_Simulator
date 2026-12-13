cmake_minimum_required(VERSION 3.16)

project(atm VERSION 0.0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(MSVC)
    add_compile_options(/utf-8)
endif()

find_package(Qt6 REQUIRED COMPONENTS Core Widgets)

function(atm_deploy_qt target)
    if(WIN32 AND TARGET Qt6::windeployqt)
        add_custom_command(TARGET ${target} POST_BUILD
            COMMAND Qt6::windeployqt --no-translations "$<TARGET_FILE:${target}>"
            COMMENT "Deploying Qt runtime for ${target}"
            VERBATIM
        )
    endif()
endfunction()

add_subdirectory(src/domain)
add_subdirectory(src/factories)
add_subdirectory(src/services)
add_subdirectory(src/security)
add_subdirectory(src/ui)

add_executable(atm_app WIN32
    src/main.cpp
)

target_link_libraries(atm_app PRIVATE atm_ui Qt6::Widgets)
atm_deploy_qt(atm_app)

include(CTest)
if(BUILD_TESTING)
    add_subdirectory(tests)
endif()