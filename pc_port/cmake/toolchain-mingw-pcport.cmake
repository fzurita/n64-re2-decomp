# Bare MinGW-w64 POSIX cross-toolchain for RE2 pc_port ONLY.
set(CMAKE_SYSTEM_NAME Windows)
set(CMAKE_SYSTEM_PROCESSOR AMD64)

find_program(RE2_MINGW_C   NAMES x86_64-w64-mingw32-gcc-posix   REQUIRED)
find_program(RE2_MINGW_CXX NAMES x86_64-w64-mingw32-g++-posix   REQUIRED)
find_program(RE2_MINGW_RC  NAMES x86_64-w64-mingw32-windres     REQUIRED)

set(CMAKE_C_COMPILER   ${RE2_MINGW_C})
set(CMAKE_CXX_COMPILER ${RE2_MINGW_CXX})
set(CMAKE_RC_COMPILER  ${RE2_MINGW_RC})

set(CMAKE_FIND_ROOT_PATH /usr/x86_64-w64-mingw32)
set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_PACKAGE ONLY)

set(CMAKE_EXE_LINKER_FLAGS_INIT "-static -static-libgcc -static-libstdc++")

# Header-only shims (execinfo.h backtrace stub, dlfcn.h) — include path ONLY.
get_filename_component(_pc_winport_inc "${CMAKE_CURRENT_LIST_DIR}/win32_shims" ABSOLUTE)
if(EXISTS "${_pc_winport_inc}/execinfo.h")
  set(CMAKE_C_FLAGS_INIT "-isystem ${_pc_winport_inc}")
  set(CMAKE_CXX_FLAGS_INIT "-isystem ${_pc_winport_inc}")
  message(STATUS "[toolchain-mingw-pcport] win32 shims (include-only): ${_pc_winport_inc}")
endif()
