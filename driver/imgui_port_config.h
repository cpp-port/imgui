#pragma once

#if defined(_WIN32)
#  if defined(IMGUI_PORT_BUILD)
#    define IMGUI_API __declspec(dllexport)
#  else
#    define IMGUI_API __declspec(dllimport)
#  endif
#endif
