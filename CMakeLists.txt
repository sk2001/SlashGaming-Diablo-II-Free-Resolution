cmake_minimum_required(VERSION 3.24)

# Name of the project, also is the name of the file
project(SGD2FreeRes)

# Define requirements for C
set(CMAKE_C_STANDARD 90)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Define requirements for C++
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Link the C/C++ runtime statically, so that the DLL does not require the
# Visual C++ Redistributable. Must be set before adding the dependencies, some
# of which declare an older CMake version.
set(CMAKE_POLICY_DEFAULT_CMP0091 NEW)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

# External dependencies
add_subdirectory(external)

# The patch shims are assembled with MASM, which comes with Visual Studio
# The shims have no exception handler: the DLL can keep the SafeSEH table
set(CMAKE_ASM_MASM_FLAGS_INIT "/safeseh")
enable_language(ASM_MASM)

# Remove MinGW compiled binary "lib" prefix
if (MINGW)
    set(CMAKE_IMPORT_LIBRARY_PREFIX "")
    set(CMAKE_SHARED_LIBRARY_PREFIX "")
    set(CMAKE_STATIC_LIBRARY_PREFIX "")
endif (MINGW)

# List all of the source files here
set(PROJECT_DIR "${CMAKE_CURRENT_SOURCE_DIR}/SlashGaming-Diablo-II-Free-Resolution")

set(RESOURCE_FILES
    "${PROJECT_DIR}/resource/resource.rc"
)

set(CPP_FILES
    "${PROJECT_DIR}/src/helper/800_interface_bar.cc"
    "${PROJECT_DIR}/src/helper/abstract_multiversion_patch.cpp"
    "${PROJECT_DIR}/src/helper/abstract_version_patch.cpp"
    "${PROJECT_DIR}/src/helper/cel_file_collection.cc"
    "${PROJECT_DIR}/src/helper/custom_mpq.cc"
    "${PROJECT_DIR}/src/helper/game_resolution.cc"
    "${PROJECT_DIR}/src/helper/glide3x_d2dx.cpp"
    "${PROJECT_DIR}/src/helper/patch_address_and_size.cpp"
    "${PROJECT_DIR}/src/helper/position_realignment.cc"
    "${PROJECT_DIR}/src/helper/visible_rooms.cpp"
    "${PROJECT_DIR}/src/patches/patches.cc"
    "${PROJECT_DIR}/src/sgd2mapi_extension/game_function/d2client_function/d2client_draw_screens.cpp"
    "${PROJECT_DIR}/src/sgd2mapi_extension/game_variable/d2gfx/is_perspective_mode_enabled.cpp"
    "${PROJECT_DIR}/src/config.cc"
    "${PROJECT_DIR}/src/dll_main.cc"
    "${PROJECT_DIR}/src/sgd2fml_mod_exports.cc"
    "${PROJECT_DIR}/src/helper/checksum_hash.c"
)

set(ASM_FILES
    "${PROJECT_DIR}/src/helper/cel_file_collection_asm.asm"
)

set(PCH_C_FILES
    "${PROJECT_DIR}/src/pch.h"
)

set(PCH_CXX_FILES
    "${PROJECT_DIR}/src/pch.hpp"
)

set(SOURCE_FILES
    ${RESOURCE_FILES}

    ${CPP_FILES}
    ${ASM_FILES}
)

# Output DLL
add_library(${PROJECT_NAME} SHARED ${SOURCE_FILES})
target_include_directories(${PROJECT_NAME} PRIVATE
    "${PROJECT_DIR}/src"
    "${PROJECT_DIR}/include")
target_precompile_headers(${PROJECT_NAME} PRIVATE
    "$<$<COMPILE_LANGUAGE:C>:${PCH_C_FILES}>"
    "$<$<COMPILE_LANGUAGE:CXX>:${PCH_CXX_FILES}>"
)

add_subdirectory("src")

add_subdirectory(${PROJECT_DIR})

add_dependencies(${PROJECT_NAME}
    libSGD2MAPI
    SGD2FreeRes.Common
    rapidjson
    mjsoni)
target_link_libraries(${PROJECT_NAME} PUBLIC
    libSGD2MAPI
    SGD2FreeRes.Common
    rapidjson
    mjsoni)
get_target_property(SOURCE_FILES ${PROJECT_NAME} SOURCES)
source_group(TREE ${CMAKE_CURRENT_SOURCE_DIR} FILES ${SOURCE_FILES})

# MSVC options
if (MSVC)
    target_compile_definitions(${PROJECT_NAME} PRIVATE NOMINMAX _CRT_SECURE_NO_WARNINGS)
endif (MSVC)

# MinGW options
if (MINGW)
    target_compile_options(${PROJECT_NAME} PRIVATE "-std=c++20")
endif (MINGW)

install(TARGETS ${PROJECT_NAME})
