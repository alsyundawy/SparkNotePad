cmake_minimum_required(VERSION 3.21)

file(READ "${CMAKE_CURRENT_SOURCE_DIR}/VERSION" _SNP_RAW_VERSION)
string(STRIP "${_SNP_RAW_VERSION}" SNP_APP_VERSION)
if(NOT SNP_APP_VERSION MATCHES "^([0-9]+)\\.([0-9]+)\\.([0-9]+)(-([0-9A-Za-z.-]+))?$")
    message(FATAL_ERROR "Invalid semantic version in VERSION file: '${SNP_APP_VERSION}'")
endif()
set(_SNP_BASE_VERSION "${CMAKE_MATCH_1}.${CMAKE_MATCH_2}.${CMAKE_MATCH_3}")

project(SparkNotePad
    VERSION ${_SNP_BASE_VERSION}
    DESCRIPTION "Lightweight Scintilla-based text and source code editor for macOS and Linux"
    LANGUAGES C CXX
)

if(APPLE)
    enable_language(OBJCXX)
endif()

set(APP_VERSION "${SNP_APP_VERSION}")
set(APP_DISTRIBUTION "" CACHE STRING "Distribution type")
string(TIMESTAMP CURRENT_YEAR "%Y")
set(APP_COPYRIGHT "Copyright 2019-${CURRENT_YEAR} Justin Dailey & SparkNotePad Contributors")
set(APP_COPYRIGHT_BUILDER "Copyright ${CURRENT_YEAR} HARRY DS ALSYUNDAWY (SparkNotePad Maintainer)")

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(${CMAKE_SOURCE_DIR}/cmake/pins.cmake)
string(REGEX REPLACE "^([0-9]+\\.[0-9]+)\\..*$" "\\1.x" SNP_SCINTILLA_SERIES "${SNP_SCINTILLA_VERSION}")
string(REGEX REPLACE "^([0-9]+\\.[0-9]+)\\..*$" "\\1.x" SNP_LEXILLA_SERIES "${SNP_LEXILLA_VERSION}")

execute_process(
    COMMAND git rev-parse --short=8 HEAD
    WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
    OUTPUT_VARIABLE SNP_GIT_COMMIT
    ERROR_QUIET
    OUTPUT_STRIP_TRAILING_WHITESPACE
    RESULT_VARIABLE _snp_git_rev_rc
)
if(NOT _snp_git_rev_rc EQUAL 0 OR "${SNP_GIT_COMMIT}" STREQUAL "")
    set(SNP_GIT_COMMIT "unknown")
endif()

execute_process(
    COMMAND git rev-list --count HEAD
    WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
    OUTPUT_VARIABLE SNP_BUILD_NUMBER
    ERROR_QUIET
    OUTPUT_STRIP_TRAILING_WHITESPACE
    RESULT_VARIABLE _snp_git_cnt_rc
)
if(NOT _snp_git_cnt_rc EQUAL 0 OR NOT SNP_BUILD_NUMBER MATCHES "^[0-9]+$")
    set(SNP_BUILD_NUMBER "1")
endif()

math(EXPR _SNP_VERSION_CODE "${PROJECT_VERSION_MAJOR} * 10000 + ${PROJECT_VERSION_MINOR} * 100 + ${PROJECT_VERSION_PATCH}")
set(SNP_MACOS_BUNDLE_VERSION "${_SNP_VERSION_CODE}.${SNP_BUILD_NUMBER}")
if(DEFINED CMAKE_OSX_DEPLOYMENT_TARGET AND NOT "${CMAKE_OSX_DEPLOYMENT_TARGET}" STREQUAL "")
    set(SNP_MACOS_MIN_VERSION "${CMAKE_OSX_DEPLOYMENT_TARGET}")
else()
    set(SNP_MACOS_MIN_VERSION "12.0")
endif()

file(MAKE_DIRECTORY "${CMAKE_BINARY_DIR}/generated/sparknotepad")
configure_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/src/version.h.in"
    "${CMAKE_BINARY_DIR}/generated/sparknotepad/version.h"
    @ONLY
)
if(APPLE AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/deploy/macos/info.plist.in")
    configure_file(
        "${CMAKE_CURRENT_SOURCE_DIR}/deploy/macos/info.plist.in"
        "${CMAKE_BINARY_DIR}/generated/Info.plist"
        @ONLY
    )
endif()
include_directories("${CMAKE_BINARY_DIR}/generated")
option(SNP_WERROR "Enable warnings-as-errors for SparkNotePad-owned C++ targets" OFF)

function(snp_apply_project_warnings target_name)
    if(SNP_WERROR AND TARGET ${target_name})
        if(MSVC)
            target_compile_options(${target_name} PRIVATE /W4 /WX)
        else()
            target_compile_options(${target_name} PRIVATE -Wall -Wextra -Werror -Wno-deprecated-pragma)
            if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU" AND CMAKE_CXX_COMPILER_VERSION VERSION_LESS "15.0")
                # Work around GCC 12-14 -O3 -Warray-bounds false positive inside Qt 6 qarraydatapointer.h (QTBUG-116487)
                target_compile_options(${target_name} PRIVATE -Wno-array-bounds)
            endif()
        endif()
    endif()
endfunction()

add_compile_definitions(SCI_OWNREGEX)

if(MSVC)
    # https://stackoverflow.com/questions/78598141/first-stdmutexlock-crashes-in-application-built-with-latest-visual-studio
    add_compile_definitions(_DISABLE_CONSTEXPR_MUTEX_CONSTRUCTOR)
    add_compile_options(/guard:cf)
    add_link_options(/guard:cf)
endif()

if(UNIX AND NOT APPLE)
    add_compile_options(-fstack-protector-strong -D_FORTIFY_SOURCE=2)
    add_link_options(-Wl,-z,relro -Wl,-z,now)
endif()

if(CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    add_compile_options(-Wno-deprecated-pragma)
endif()

set(QT_NO_PRIVATE_MODULE_WARNING ON)

find_package(Qt6
    REQUIRED
        COMPONENTS
            Core
            Gui
            Widgets
            Network
            PrintSupport
            Core5Compat
            Svg
        OPTIONAL_COMPONENTS
            GuiPrivate
)

find_package(OpenSSL REQUIRED)
if(APPLE)
    get_filename_component(_OPENSSL_LIB_DIR "${OPENSSL_CRYPTO_LIBRARY}" DIRECTORY)
    if(EXISTS "${_OPENSSL_LIB_DIR}/libcrypto.a")
        set(SPARK_OPENSSL_CRYPTO "${_OPENSSL_LIB_DIR}/libcrypto.a")
    else()
        set(SPARK_OPENSSL_CRYPTO OpenSSL::Crypto)
    endif()
else()
    set(SPARK_OPENSSL_CRYPTO OpenSSL::Crypto)
endif()

set(CMAKE_AUTORCC ON)
if(COMMAND qt_standard_project_setup)
    qt_standard_project_setup()
else()
    set(CMAKE_AUTOMOC ON)
    set(CMAKE_AUTOUIC ON)
    include(GNUInstallDirs)
endif()

if(APPLE)
    add_link_options(-Wl,-dead_strip)
    if(CMAKE_OSX_DEPLOYMENT_TARGET AND CMAKE_OSX_DEPLOYMENT_TARGET VERSION_LESS "11.0")
        if(CMAKE_CXX_COMPILER_ID MATCHES "AppleClang" AND CMAKE_CXX_COMPILER_VERSION VERSION_GREATER_EQUAL "15.0")
            add_link_options(-Wl,-ld_classic)
        endif()
    endif()
    # Fix for Qt 6 on modern macOS SDKs (Xcode 15+) where Apple removed AGL.framework
    # 1. Remove AGL framework references from Qt6 interface link libraries
    foreach(_qt_comp Core Gui Widgets Network PrintSupport Core5Compat OpenGL Gui_OpenGL)
        if(TARGET Qt6::${_qt_comp})
            get_target_property(_libs Qt6::${_qt_comp} INTERFACE_LINK_LIBRARIES)
            if(_libs)
                set(_filtered_libs "")
                foreach(_item ${_libs})
                    if(NOT "${_item}" MATCHES "AGL")
                        list(APPEND _filtered_libs "${_item}")
                    endif()
                endforeach()
                set_target_properties(Qt6::${_qt_comp} PROPERTIES INTERFACE_LINK_LIBRARIES "${_filtered_libs}")
            endif()
        endif()
    endforeach()

    # 2. Provide a stub AGL framework fallback so -framework AGL never causes linker failure
    set(DUMMY_FRAMEWORK_DIR "${CMAKE_BINARY_DIR}/dummy_frameworks")
    set(DUMMY_AGL_DIR "${DUMMY_FRAMEWORK_DIR}/AGL.framework")
    if(NOT EXISTS "${DUMMY_AGL_DIR}/AGL")
        file(MAKE_DIRECTORY "${DUMMY_AGL_DIR}")
        execute_process(
            COMMAND ${CMAKE_CXX_COMPILER} -dynamiclib -xc /dev/null -o "${DUMMY_AGL_DIR}/AGL"
            OUTPUT_QUIET ERROR_QUIET
        )
    endif()
    link_directories(BEFORE "${DUMMY_FRAMEWORK_DIR}")

    if(TARGET Cups::Cups)
        set_target_properties(Cups::Cups PROPERTIES INTERFACE_INCLUDE_DIRECTORIES "")
    endif()

    # 3. Remove SDK /usr/include from Qt6 interface include directories on macOS
    foreach(_qt_comp Core Gui Widgets Network PrintSupport Core5Compat OpenGL Gui_OpenGL PrintSupportPrivate)
        if(TARGET Qt6::${_qt_comp})
            get_target_property(_inc_dirs Qt6::${_qt_comp} INTERFACE_INCLUDE_DIRECTORIES)
            if(_inc_dirs)
                set(_filtered_inc_dirs "")
                foreach(_item ${_inc_dirs})
                    if(NOT "${_item}" MATCHES "usr/include")
                        list(APPEND _filtered_inc_dirs "${_item}")
                    endif()
                endforeach()
                set_target_properties(Qt6::${_qt_comp} PROPERTIES INTERFACE_INCLUDE_DIRECTORIES "${_filtered_inc_dirs}")
            endif()
        endif()
    endforeach()
endif()

set(CPM_SOURCE_CACHE "${CMAKE_SOURCE_DIR}/.cpm-cache" CACHE PATH "CPM source cache directory")

option(SNP_USE_SIMDUTF "Enable optional SIMD UTF-8/UTF-16 acceleration via simdutf" OFF)

add_subdirectory(thirdparty)

if(SNP_WERROR)
    foreach(_tp_target scintilla lexilla lua uchardet simdutf qtadvanceddocking-qt6 SingleApplication editorconfig-core-qt)
        if(TARGET ${_tp_target})
            get_target_property(_tp_incs ${_tp_target} INTERFACE_INCLUDE_DIRECTORIES)
            if(_tp_incs)
                set_target_properties(${_tp_target} PROPERTIES INTERFACE_SYSTEM_INCLUDE_DIRECTORIES "${_tp_incs}")
            endif()
        endif()
    endforeach()
endif()

add_subdirectory(src)
add_subdirectory(tools)
if(DEFINED SNP_BUILD_TESTS)
    set(BUILD_TESTS "${SNP_BUILD_TESTS}" CACHE BOOL "Build SparkNotePad unit tests" FORCE)
endif()
option(BUILD_TESTS "Build SparkNotePad unit tests" ON)
if(BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()


include(${CMAKE_SOURCE_DIR}/cmake/Packaging.cmake)

find_package(Python3 COMPONENTS Interpreter REQUIRED)
add_custom_target(enrich_compile_commands
    COMMAND "${Python3_EXECUTABLE}" "${CMAKE_SOURCE_DIR}/scripts/generate_compilation_database.py"
    COMMENT "Enriching compile_commands.json with C++20 header entries"
)
