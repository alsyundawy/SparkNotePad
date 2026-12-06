cmake_minimum_required(VERSION 3.21)

project(SparkNotePadFuzz LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

get_filename_component(SNP_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/../.." ABSOLUTE)

add_subdirectory("${SNP_ROOT}/thirdparty/lexilla" lexilla_fuzz_build)
target_include_directories(lexilla PRIVATE "${SNP_ROOT}/thirdparty/scintilla/include")
target_compile_options(lexilla PRIVATE -O1 -g -fno-omit-frame-pointer -fsanitize=fuzzer-no-link,address,undefined)
set_source_files_properties(
    "${SNP_ROOT}/thirdparty/lexilla/test/TestDocument.cxx"
    PROPERTIES COMPILE_OPTIONS "-w"
)

add_executable(fuzz_lexers
    fuzz_lexers.cpp
    "${SNP_ROOT}/thirdparty/lexilla/test/TestDocument.cxx"
)

target_include_directories(fuzz_lexers PRIVATE
    "${SNP_ROOT}/thirdparty/scintilla/include"
    "${SNP_ROOT}/thirdparty/lexilla/include"
    "${SNP_ROOT}/thirdparty/lexilla/test"
)

target_compile_options(fuzz_lexers PRIVATE
    -O1 -g -fno-omit-frame-pointer -fsanitize=fuzzer,address,undefined
    -Wall -Wextra -Werror
)

target_link_options(fuzz_lexers PRIVATE
    -fsanitize=fuzzer,address,undefined
)

target_link_libraries(fuzz_lexers PRIVATE lexilla)
