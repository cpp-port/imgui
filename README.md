# Dear ImGui external build

Builds the Dear ImGui 1.93.1 core and demo as a shared library. CMake verifies
the upstream archive against its pinned SHA-256. The driver builds the
unmodified sources. Applications select and build their own backends.

```sh
cmake --preset linux-release
cmake --build --preset linux-release
cmake --install build/linux-release
```

Use the Linux preset inside Jammy when targeting glibc 2.35. On Windows, run
the matching Windows preset from a Visual Studio developer environment. For
ReactOS, configure with a 32-bit MinGW MSVCRT toolchain and
`-D__REACTOS__=ON`. A native macOS build can select architectures through
`CMAKE_OSX_ARCHITECTURES`.

The install contains public headers under `include/imgui`, the shared
library under `binary`, and the Windows import library or macOS linkable dylib
under `library`. CMake consumers can add the formula as a subdirectory and
link to `ImGui::ImGui` to pick up the build dependency and header settings.
Windows consumers linking the installed DLL without CMake can define
`IMGUI_USER_CONFIG="imgui_port_config.h"` to import symbols. Set
`IMGUI_ARCHIVE` to the same verified archive on disk for offline builds.
