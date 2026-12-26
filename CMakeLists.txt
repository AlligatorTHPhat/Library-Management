cmake_minimum_required(VERSION 3.16)
project(LibraryManager LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(LibraryManager
    src/auth/Auth.cpp
    src/main.cpp
    src/models/Book.cpp
    src/models/LoanSlip.cpp
    src/models/Reader.cpp
    src/services/BookService.cpp
    src/services/SlipService.cpp
    src/ui/Menu.cpp
    src/utils/DateUtils.cpp
    src/utils/FileUtils.cpp
)
target_include_directories(LibraryManager PRIVATE include)

if(MSVC)
    target_compile_options(LibraryManager PRIVATE /utf-8)
    target_compile_definitions(LibraryManager PRIVATE _CRT_SECURE_NO_WARNINGS)
endif()
