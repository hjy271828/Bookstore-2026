cmake_minimum_required(VERSION 3.10)
project(Bookstore)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -g")

include_directories(include)

set(SOURCES
    src/BlockList.cpp
    src/Exception.cpp
    src/FileManager.cpp
    src/Lexer.cpp
    src/main.cpp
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

add_executable(code ${SOURCES})
