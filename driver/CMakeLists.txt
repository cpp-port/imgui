cmake_minimum_required(VERSION 3.17)
project(imgui_driver LANGUAGES CXX)

if(__REACTOS__ AND (NOT MINGW OR NOT CMAKE_SIZEOF_VOID_P EQUAL 4))
    message(FATAL_ERROR "The ReactOS profile requires a 32-bit MinGW MSVCRT toolchain.")
endif()

add_library(imgui SHARED
    "${IMGUI_SOURCE_DIR}/imgui.cpp"
    "${IMGUI_SOURCE_DIR}/imgui_demo.cpp"
    "${IMGUI_SOURCE_DIR}/imgui_draw.cpp"
    "${IMGUI_SOURCE_DIR}/imgui_tables.cpp"
    "${IMGUI_SOURCE_DIR}/imgui_widgets.cpp")
target_compile_features(imgui PRIVATE cxx_std_11)
if(WIN32)
    set_target_properties(imgui PROPERTIES PREFIX "")
    target_compile_definitions(imgui PRIVATE IMGUI_USER_CONFIG="imgui_port_config.h" IMGUI_PORT_BUILD)
    target_include_directories(imgui PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}")
    install(FILES imgui_port_config.h DESTINATION include/imgui)
elseif(APPLE)
    set_target_properties(imgui PROPERTIES INSTALL_NAME_DIR "@rpath")
    install(TARGETS imgui LIBRARY DESTINATION library)
else()
    set_target_properties(imgui PROPERTIES INSTALL_RPATH "$ORIGIN")
endif()

if(__REACTOS__)
    target_compile_definitions(imgui PRIVATE __REACTOS__)
endif()
install(TARGETS imgui RUNTIME DESTINATION binary LIBRARY DESTINATION binary ARCHIVE DESTINATION library)
if(MSVC)
    install(FILES "$<TARGET_PDB_FILE:imgui>" DESTINATION binary CONFIGURATIONS Debug OPTIONAL)
endif()
install(FILES
    "${IMGUI_SOURCE_DIR}/imgui.h" "${IMGUI_SOURCE_DIR}/imconfig.h"
    "${IMGUI_SOURCE_DIR}/imgui_internal.h" "${IMGUI_SOURCE_DIR}/imstb_rectpack.h"
    "${IMGUI_SOURCE_DIR}/imstb_textedit.h" "${IMGUI_SOURCE_DIR}/imstb_truetype.h"
    DESTINATION include/imgui)
install(FILES "${IMGUI_SOURCE_DIR}/LICENSE.txt" DESTINATION share/licenses/imgui)
