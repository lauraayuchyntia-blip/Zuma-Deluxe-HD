# Minimal CMake build for the vendored libopenmpt sources (no external deps).
# NOTE: upstream .gitignore has "*.txt", so this file was never committed.
cmake_minimum_required(VERSION 3.10)
project(libopenmpt_vendored LANGUAGES C CXX)

file(GLOB_RECURSE OPENMPT_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/common/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/soundlib/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/sounddsp/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/libopenmpt/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
)
# test sources
list(FILTER OPENMPT_SOURCES EXCLUDE REGEX "/tests?/")

add_library(libopenmpt STATIC ${OPENMPT_SOURCES})
set_target_properties(libopenmpt PROPERTIES CXX_STANDARD 17 CXX_STANDARD_REQUIRED ON POSITION_INDEPENDENT_CODE ON)
target_include_directories(libopenmpt PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}"
    "${CMAKE_CURRENT_SOURCE_DIR}/common"
    "${CMAKE_CURRENT_SOURCE_DIR}/src"
)
# zuma.mo3 stores its samples as Ogg Vorbis; without these the instruments are silent.
target_compile_definitions(libopenmpt PRIVATE LIBOPENMPT_BUILD MPT_BUILD_CMAKE
    MPT_WITH_OGG MPT_WITH_VORBIS MPT_WITH_VORBISFILE)
target_link_libraries(libopenmpt PUBLIC vorbisfile vorbis ogg)
if(NOT MSVC)
    target_compile_options(libopenmpt PRIVATE -w)
endif()
