cmake_minimum_required(VERSION 3.10)
project(Bookstore)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT EMSCRIPTEN)
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -g")
endif()

include_directories(include)

set(SOURCES
    src/BlockList.cpp
    src/Exception.cpp
    src/FileManager.cpp
    src/Lexer.cpp
    src/Server.cpp
    src/Token.cpp
    src/Type.cpp
    src/UsersManager.cpp
    src/BooksManager.cpp
    src/LogManager.cpp
    src/Utils.cpp
    src/Commands/UserCommands.cpp
    src/Commands/BookCommands.cpp
    src/Commands/LogCommands.cpp
    src/Parser/UserParser.cpp
    src/Parser/BookParser.cpp
    src/Parser/LogParser.cpp
)

add_library(bookstore_core STATIC ${SOURCES})
add_executable(code src/main.cpp)
target_link_libraries(code PRIVATE bookstore_core)

add_executable(bookstore_web EXCLUDE_FROM_ALL frontend/bridge.cpp)
target_link_libraries(bookstore_web PRIVATE bookstore_core)

if(EMSCRIPTEN)
    add_subdirectory(frontend/wasm)
endif()
