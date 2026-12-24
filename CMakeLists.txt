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
get_filename_component(default_external_root
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../../operating_system/external_build" ABSOLUTE)
set(EXTERNAL_BUILD_ROOT "${default_external_root}" CACHE PATH "Shared external_build root")
get_filename_component(EXTERNAL_BUILD_ROOT "${EXTERNAL_BUILD_ROOT}" ABSOLUTE)
if(CMAKE_CXX_COMPILER_ARCHITECTURE_ID STREQUAL "ARM64" OR CMAKE_SYSTEM_PROCESSOR MATCHES "^(arm64|aarch64|ARM64)$")
    set(target_arch arm64)
elseif(CMAKE_SIZEOF_VOID_P EQUAL 8)
    set(target_arch x64)
elseif(WIN32)
    set(target_arch Win32)
else()
    set(target_arch x86)
endif()
if(WIN32)
    if(MSVC)
        set(toolchain_name msvc)
    else()
        set(toolchain_name mingw)
    endif()
else()
    string(TOLOWER "${CMAKE_CXX_COMPILER_ID}" toolchain_name)
    if(NOT toolchain_name)
        set(toolchain_name unix)
    endif()
endif()
set(imgui_build_type "${CMAKE_BUILD_TYPE}")
if(NOT imgui_build_type)
    set(imgui_build_type Release)
endif()
set(IMGUI_INSTALL_DIR
    "${EXTERNAL_BUILD_ROOT}/_prefix/user-generation1/imgui/${toolchain_name}/${target_arch}/${imgui_build_type}"
    CACHE PATH "Installed ImGui prefix")
get_filename_component(IMGUI_INSTALL_DIR "${IMGUI_INSTALL_DIR}" ABSOLUTE)
set(IMGUI_SDK "${IMGUI_INSTALL_DIR}")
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
