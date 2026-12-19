cmake_minimum_required(VERSION 3.17)
project(imgui_port LANGUAGES CXX)

include(ExternalProject)
if(POLICY CMP0135)
    cmake_policy(SET CMP0135 NEW)
endif()
if(CMAKE_CONFIGURATION_TYPES)
    message(FATAL_ERROR "Use a single-configuration CMake generator for the ImGui formula.")
endif()

set(imgui_version 1.93.1)
set(hash_1.93.1 ab054563b427b32d3096a1bd975813d355aaabecfeb537f13cfda9d1dedfe2af)
set(IMGUI_ARCHIVE "https://codeload.github.com/ocornut/imgui/tar.gz/refs/tags/v${imgui_version}"
    CACHE STRING "Dear ImGui release archive URL or local file")
set(IMGUI_SDK "${CMAKE_CURRENT_BINARY_DIR}/sdk")
set(runtime "${IMGUI_SDK}/binary/${CMAKE_SHARED_LIBRARY_PREFIX}imgui${CMAKE_SHARED_LIBRARY_SUFFIX}")
set(byproducts "${runtime}")
if(WIN32)
    set(import_library "${IMGUI_SDK}/library/${CMAKE_IMPORT_LIBRARY_PREFIX}imgui${CMAKE_IMPORT_LIBRARY_SUFFIX}")
    list(APPEND byproducts "${import_library}")
endif()

set(toolchain_arguments "-DCMAKE_CXX_COMPILER:FILEPATH=${CMAKE_CXX_COMPILER}")
if(CMAKE_TOOLCHAIN_FILE)
    list(APPEND toolchain_arguments "-DCMAKE_TOOLCHAIN_FILE:FILEPATH=${CMAKE_TOOLCHAIN_FILE}")
endif()
if(APPLE)
    string(REPLACE ";" "|" architectures "${CMAKE_OSX_ARCHITECTURES}")
    list(APPEND toolchain_arguments "-DCMAKE_OSX_ARCHITECTURES:STRING=${architectures}"
        "-DCMAKE_OSX_DEPLOYMENT_TARGET:STRING=${CMAKE_OSX_DEPLOYMENT_TARGET}"
        "-DCMAKE_OSX_SYSROOT:STRING=${CMAKE_OSX_SYSROOT}")
endif()

ExternalProject_Add(imgui_build
    URL "${IMGUI_ARCHIVE}" URL_HASH "SHA256=${hash_${imgui_version}}"
    INSTALL_DIR "${IMGUI_SDK}"
    CONFIGURE_COMMAND "${CMAKE_COMMAND}" -S "${CMAKE_CURRENT_SOURCE_DIR}/driver" -B <BINARY_DIR>
        -G "${CMAKE_GENERATOR}" ${toolchain_arguments}
        "-DCMAKE_BUILD_TYPE:STRING=${CMAKE_BUILD_TYPE}" "-DCMAKE_INSTALL_PREFIX:PATH=<INSTALL_DIR>"
        "-DIMGUI_SOURCE_DIR:PATH=<SOURCE_DIR>" "-D__REACTOS__:BOOL=${__REACTOS__}"
    BUILD_COMMAND "${CMAKE_COMMAND}" --build <BINARY_DIR> --target install
    BUILD_BYPRODUCTS ${byproducts}
    INSTALL_COMMAND ""
    LIST_SEPARATOR "|")

file(MAKE_DIRECTORY "${IMGUI_SDK}/include/imgui")
add_library(imgui SHARED IMPORTED GLOBAL)
add_library(ImGui::ImGui ALIAS imgui)
add_dependencies(imgui imgui_build)
set_target_properties(imgui PROPERTIES
    IMPORTED_LOCATION "${runtime}"
    INTERFACE_INCLUDE_DIRECTORIES "${IMGUI_SDK}/include;${IMGUI_SDK}/include/imgui")
if(WIN32)
    set_target_properties(imgui PROPERTIES IMPORTED_IMPLIB "${import_library}")
    target_compile_definitions(imgui INTERFACE IMGUI_USER_CONFIG="imgui_port_config.h")
endif()

install(DIRECTORY "${IMGUI_SDK}/" DESTINATION .)
