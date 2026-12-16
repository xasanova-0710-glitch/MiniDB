
cmake_minimum_required(VERSION 3.24)

project(MiniDB LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Основное приложение
file(GLOB COMMAND_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/Commands/*.cpp"
)

add_executable(MiniDB
    main.cpp
    ${COMMAND_SOURCES}
)

target_include_directories(MiniDB PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
)

# Предупреждения компилятора
if(MSVC)
    target_compile_options(MiniDB PRIVATE /W4 /permissive-)
else()
    target_compile_options(MiniDB PRIVATE -Wall -Wextra -Wpedantic)
endif()

# Google Test
include(FetchContent)

FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.17.0.zip
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)

FetchContent_MakeAvailable(googletest)

enable_testing()

# Тесты
add_executable(MiniDBTests
    tests/DatabaseTests.cpp
    tests/TableTests.cpp
    tests/ConditionTests.cpp
    tests/ValueTests.cpp
    tests/ParserTests.cpp
    tests/CommandTests.cpp
    tests/SaveLoadTests.cpp
    tests/RemainingCommandTests.cpp
    ${COMMAND_SOURCES}
)

target_link_libraries(MiniDBTests PRIVATE
    GTest::gtest_main
)

target_include_directories(MiniDBTests PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
)

if(MSVC)
    target_compile_options(MiniDBTests PRIVATE /W4 /permissive-)
else()
    target_compile_options(MiniDBTests PRIVATE -Wall -Wextra -Wpedantic)
endif()

include(GoogleTest)
gtest_discover_tests(MiniDBTests)
