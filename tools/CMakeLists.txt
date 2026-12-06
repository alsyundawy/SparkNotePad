set_source_files_properties(
    ${CMAKE_SOURCE_DIR}/thirdparty/lexilla/test/TestDocument.cxx
    PROPERTIES COMPILE_OPTIONS "-w"
)

add_executable(lexer_probe
    lexer_probe.cpp
    ${CMAKE_SOURCE_DIR}/thirdparty/lexilla/test/TestDocument.cxx
)

target_include_directories(lexer_probe
    PRIVATE
        ${CMAKE_SOURCE_DIR}/thirdparty/scintilla/include
        ${CMAKE_SOURCE_DIR}/thirdparty/lexilla/include
        ${CMAKE_SOURCE_DIR}/thirdparty/lexilla/test
)

target_link_libraries(lexer_probe
    PRIVATE
        lexilla
        scintilla
)

snp_apply_project_warnings(lexer_probe)

add_executable(profile_probe
    profile_probe.cpp
)

target_include_directories(profile_probe
    PRIVATE
        ${CMAKE_SOURCE_DIR}/thirdparty/lua/src
)

target_link_libraries(profile_probe
    PRIVATE
        lua
)

snp_apply_project_warnings(profile_probe)
