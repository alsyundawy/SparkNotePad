include(${CMAKE_SOURCE_DIR}/cmake/CPM.cmake)

CPMAddPackage(
    NAME ads
    GITHUB_REPOSITORY githubuser0xFFFF/Qt-Advanced-Docking-System
    GIT_TAG v5.1.1
    EXCLUDE_FROM_ALL YES
    OPTIONS
        "BUILD_STATIC ON"
        "BUILD_EXAMPLES OFF"
)

set(QAPPLICATION_CLASS QApplication CACHE STRING "Inheritance class for SingleApplication" FORCE)
CPMAddPackage(
    NAME SingleApplication
    GITHUB_REPOSITORY itay-grudev/SingleApplication
    GIT_TAG v3.5.6
    EXCLUDE_FROM_ALL YES
)

CPMAddPackage(
    NAME editorconfig_core_qt
    GITHUB_REPOSITORY editorconfig/editorconfig-core-qt
    GIT_TAG ab62f0554abf2bbe4d45427b36a8b2f81ca7b4ab
    EXCLUDE_FROM_ALL YES
)

add_subdirectory(lua)
add_subdirectory(scintilla)
add_subdirectory(lexilla)
add_subdirectory(uchardet)
if(SNP_USE_SIMDUTF)
    add_subdirectory(simdutf)
endif()

set_target_properties(lua uchardet PROPERTIES
    CXX_VISIBILITY_PRESET hidden
    C_VISIBILITY_PRESET hidden
    VISIBILITY_INLINES_HIDDEN ON
)

find_package(Python3 3.13 QUIET COMPONENTS Interpreter)
if(NOT Python3_FOUND)
    find_package(Python3 QUIET COMPONENTS Interpreter)
endif()
if(Python3_FOUND)
    message(STATUS "SparkNotePad: Python interpreter found: ${Python3_EXECUTABLE} (version ${Python3_VERSION})")
endif()

target_link_libraries(lexilla PRIVATE scintilla)
