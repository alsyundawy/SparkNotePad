add_library(simdutf STATIC
    simdutf.h
    simdutf.cpp
)

target_include_directories(simdutf PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}"
)

target_compile_features(simdutf PUBLIC cxx_std_20)

set_target_properties(simdutf PROPERTIES
    CXX_VISIBILITY_PRESET hidden
    C_VISIBILITY_PRESET hidden
    VISIBILITY_INLINES_HIDDEN ON
)

if(MSVC)
    target_compile_options(simdutf PRIVATE /W0)
else()
    target_compile_options(simdutf PRIVATE -w)
endif()
