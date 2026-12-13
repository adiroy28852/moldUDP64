cmake_minimum_required(VERSION 3.25)
project(moldudp64 CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON) #for clangd

option(MOLD_SANITIZE "Build with Asan + UBSan" ON)
option(MOLD_FUZZ "Build fuzz targets with clangd" OFF)

if(MOLD_SANITIZE)
	add_compile_options(-fsanitize=address,undefined -fno-omit-frame-pointer)
	add_link_options(-fsanitize=address,undefined)
endif()


add_library(mold
	src/abcd.cpp
	#will add later
)

target_include_directories(mold PUBLIC include)
target_compile_options(mold PRIVATE -Wall -Wextra -Wpedantic -Wconversion -Wshadow)

