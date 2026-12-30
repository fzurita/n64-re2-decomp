cmake_minimum_required(VERSION 3.20)
project(re2_pc_port LANGUAGES C CXX ASM)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_VISIBILITY_PRESET hidden)

# ---------------------------------------------------------------------------
# Options
# ---------------------------------------------------------------------------
option(PC_PORT_RT64 "Build vendored RT64 and wire pc_gfx to it" OFF)
option(PC_PORT_RT64_OFFLINE "RT64 offline/headless rendering (implies RT64)" OFF)
if(PC_PORT_RT64_OFFLINE)
  set(PC_PORT_RT64 ON CACHE BOOL "Build vendored RT64 and wire pc_gfx to it" FORCE)
endif()
option(PC_PORT_INTERACTIVE "Interactive SDL3/ImGui window + live input + AI audio (implies RT64 windowed)" OFF)
if(PC_PORT_INTERACTIVE)
  if(PC_PORT_RT64_OFFLINE)
    message(FATAL_ERROR "PC_PORT_INTERACTIVE=ON conflicts with PC_PORT_RT64_OFFLINE=ON")
  endif()
  set(PC_PORT_RT64 ON CACHE BOOL "Build vendored RT64 and wire pc_gfx to it" FORCE)
endif()
option(PC_PORT_MATCHED_SOURCES "Compile unified retail matched RE2 TUs" ON)
option(PC_PORT_HLE_THREADS "Cooperative fiber HLE for guest OS threads" ON)

if(PC_PORT_RT64)
  if(NOT EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/third_party/rt64/CMakeLists.txt)
    message(FATAL_ERROR "PC_PORT_RT64=ON but third_party/rt64 is absent (run bash pc_port/tools/vendor_rt64.sh)")
  endif()
  find_package(SDL3 QUIET)
  if(SDL3_FOUND AND TARGET SDL3::SDL3)
    get_target_property(_pc_sdl_inc SDL3::SDL3 INTERFACE_INCLUDE_DIRECTORIES)
    if(NOT _pc_sdl_inc AND SDL3_DIR)
      get_filename_component(_pc_sdl_prefix "${SDL3_DIR}/../../.." ABSOLUTE)
      if(EXISTS "${_pc_sdl_prefix}/include/SDL3/SDL.h")
        get_target_property(_pc_sdl_real SDL3::SDL3 ALIASED_TARGET)
        if(NOT _pc_sdl_real)
          set(_pc_sdl_real SDL3::SDL3)
        endif()
        set_target_properties(${_pc_sdl_real} PROPERTIES
          INTERFACE_INCLUDE_DIRECTORIES "${_pc_sdl_prefix}/include")
      endif()
    endif()
  endif()
  if(NOT SDL3_FOUND)
    include(FetchContent)
    set(SDL_SHARED OFF CACHE BOOL "" FORCE)
    set(SDL_STATIC ON CACHE BOOL "" FORCE)
    set(SDL_TEST_LIBRARY OFF CACHE BOOL "" FORCE)
    if(NOT WIN32)
      set(SDL_VIDEO_DRIVER_X11 ON CACHE BOOL "" FORCE)
    endif()
    set(SDL_VIDEO_DRIVER_OFFSCREEN ON CACHE BOOL "" FORCE)
    FetchContent_Declare(SDL3 GIT_REPOSITORY https://github.com/libsdl-org/SDL.git GIT_TAG release-3.2.10)
    FetchContent_MakeAvailable(SDL3)
  endif()
  set(RT64_STATIC ON CACHE BOOL "" FORCE)
  set(RT64_SDL_WINDOW_VULKAN ON CACHE BOOL "" FORCE)
  set(NFD_PORTAL ON CACHE BOOL "nativefiledialog: xdg portal instead of GTK3")
  set(ZSTD_BUILD_PROGRAMS OFF CACHE BOOL "" FORCE)
  set(ZSTD_BUILD_TESTS OFF CACHE BOOL "" FORCE)
  add_subdirectory(third_party/rt64 EXCLUDE_FROM_ALL)
  target_compile_definitions(rt64 PRIVATE RT64_NATIVE_LE_STRUCTS=1)
endif()

find_package(Python3 COMPONENTS Interpreter REQUIRED)

# --- Substrate: guest memory mirror + HLE ----------------------------------
add_library(pc_substrate STATIC
  src/pc_config.c
  src/pc_guestmem.c
  src/loader/pc_loader.c
  src/loader/pc_embedded_meta.c
  src/loader/pc_data_layout_table.c
  src/hle/pc_cop0.c
  src/hle/pc_libm_alias.c
  src/hle/pc_hle_re2_asm.c
  src/hle/pc_hle_re2_rsp.c
  src/hle/pc_hle_libultra.c
  src/hle/pc_hle_os.c
  src/hle/pc_cache_range.c
  src/hle/pc_hle_spdma.c
  src/hle/pc_persistence.c
  src/hle/pc_savestate.c
)
target_include_directories(pc_substrate PUBLIC include
  ${CMAKE_CURRENT_SOURCE_DIR}/../decomp/tools/zlib104)
target_link_libraries(pc_substrate PUBLIC m)
if(PC_PORT_HLE_THREADS)
  target_sources(pc_substrate PRIVATE
    src/hle/pc_hle_thread.c
    src/hle/pc_fiber_switch.S)
  target_link_libraries(pc_substrate PUBLIC pthread)
endif()
target_compile_options(pc_substrate PRIVATE -Wall -Wextra -Wno-unused-function -Wno-unused-parameter)

# --- Graphics HLE surface --------------------------------------------------
if(PC_PORT_RT64)
  add_library(pc_gfx STATIC src/gfx/pc_gfx_rt64.cpp)
  target_include_directories(pc_gfx PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/third_party/rt64/src
    ${CMAKE_CURRENT_SOURCE_DIR}/third_party/rt64/src/contrib
    ${CMAKE_CURRENT_SOURCE_DIR}/third_party/rt64/src/contrib/plume
    ${CMAKE_CURRENT_SOURCE_DIR}/third_party/rt64/src/contrib/imgui
    ${CMAKE_CURRENT_SOURCE_DIR}/third_party/rt64/src/contrib/hlslpp/include
    ${CMAKE_CURRENT_SOURCE_DIR}/third_party/rt64/src/contrib/mupen64plus-core/src/api
    ${CMAKE_CURRENT_SOURCE_DIR}/third_party/rt64/src/contrib/nativefiledialog-extended/src/include
    ${CMAKE_CURRENT_SOURCE_DIR}/third_party/rt64/src/contrib/stb
    ${CMAKE_CURRENT_SOURCE_DIR}/third_party/rt64/src/contrib/xxHash)
  target_compile_definitions(pc_gfx PRIVATE
    HLSL_CPU FFX_GCC IMGUI_IMPL_VULKAN_NO_PROTOTYPES)
  if(PC_PORT_RT64_OFFLINE)
    target_compile_definitions(pc_gfx PRIVATE PC_PORT_RT64_OFFLINE=1)
    target_link_libraries(pc_gfx PRIVATE SDL3::SDL3)
  endif()
  target_link_libraries(pc_gfx PUBLIC pc_substrate rt64)
else()
  add_library(pc_gfx STATIC src/gfx/pc_gfx_stub.c)
  target_link_libraries(pc_gfx PUBLIC pc_substrate)
endif()
target_include_directories(pc_gfx PUBLIC include)
if(PC_PORT_INTERACTIVE)
  target_compile_definitions(pc_gfx PRIVATE PC_PORT_INTERACTIVE=1)
endif()

# --- Interactive host layer ------------------------------------------------
if(PC_PORT_INTERACTIVE AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/src/interactive/pc_interactive.cpp")
  add_library(pc_interactive STATIC
    src/interactive/pc_interactive.cpp)
  target_include_directories(pc_interactive PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/third_party/rt64/src/contrib/imgui
    ${CMAKE_CURRENT_SOURCE_DIR}/third_party/rt64/src/contrib/imgui/backends)
  target_include_directories(pc_interactive PUBLIC include)
  target_compile_definitions(pc_interactive PRIVATE PC_PORT_INTERACTIVE=1)
  target_link_libraries(pc_interactive PUBLIC pc_substrate pc_gfx SDL3::SDL3)
endif()

# --- Matched RE2 sources directly from ../decomp/src -----------------------
if(PC_PORT_MATCHED_SOURCES)
  set(_ROM_MATCH_SRC "${CMAKE_CURRENT_SOURCE_DIR}/../decomp/src")
  set(_COMPAT_DIR    "${CMAKE_CURRENT_SOURCE_DIR}/src/matched_compat")
  set(_DECOMP_PATCH_DIR   "${CMAKE_CURRENT_SOURCE_DIR}/patches/decomp")
  set(_PATCHED_DECOMP_DIR "${CMAKE_CURRENT_BINARY_DIR}/patched_decomp")
  set(_PATCHED_MANIFEST   "${_PATCHED_DECOMP_DIR}/.manifest.txt")

  execute_process(
    COMMAND "${Python3_EXECUTABLE}"
      "${CMAKE_CURRENT_SOURCE_DIR}/tools/apply_decomp_patches.py"
      --src-dir "${_ROM_MATCH_SRC}"
      --patch-dir "${_DECOMP_PATCH_DIR}"
      --out-dir "${_PATCHED_DECOMP_DIR}"
      --manifest "${_PATCHED_MANIFEST}"
    RESULT_VARIABLE _DECOMP_PATCH_RC)
  if(NOT _DECOMP_PATCH_RC EQUAL 0)
    message(FATAL_ERROR "apply_decomp_patches.py failed (rc=${_DECOMP_PATCH_RC})")
  endif()
  set(_PATCHED_RELS "")
  if(EXISTS "${_PATCHED_MANIFEST}")
    file(STRINGS "${_PATCHED_MANIFEST}" _PATCHED_RELS)
  endif()

  file(GLOB_RECURSE _RAW_MATCHED_C RELATIVE "${_ROM_MATCH_SRC}" "${_ROM_MATCH_SRC}/*.c")
  list(SORT _RAW_MATCHED_C)

  # Exclude low-level libultra/libc/libm/libgcc TUs replaced by host libc/libm
  # and pc_hle_os / pc_hle_thread / pc_hle_libultra.
  set(_EXCLUDED_RELS
    boot/libgcc/divdi3.c
    boot/libgcc/udivdi3.c
    boot/libgcc/umoddi3.c
    boot/libultra/cosf.c
    boot/libultra/sinf.c
    boot/libultra/sprintf.c
    boot/libultra/strlen.c
    boot/libultra/xlitob.c
    boot/libultra/memcpy.c
    boot/libultra/ldiv.c
    boot/libultra/lldiv.c
    boot/libultra/strchr.c
    boot/libultra/ldtob.c
    boot/libultra/ldunscale.c
    boot/libultra/xprintf.c
    boot/libultra/proutsprintf.c
    boot/libultra/assert.c
    boot/libultra/createmesgqueue.c
    boot/libultra/gettime.c
    boot/libultra/jammesg.c
    boot/libultra/recvmesg.c
    boot/libultra/sendmesg.c
    boot/libultra/virtualtophysical.c
    boot/libultra/pigetcmdq.c
    boot/libultra/vimgr.c
    boot/libultra/viswapcontext.c
    boot/libultra/initialize.c
    boot/libultra/pimgr.c
    boot/libultra/sptask.c
    boot/libultra/sptaskstartgo.c
    boot/libultra/sptaskyielded.c
    boot/libultra/timerintr.c
    boot/libultra/timerservicesinit.c
    boot/libultra/settimer.c
    boot/libultra/stoptimer.c
    boot/libultra/controller.c
    boot/libultra/contgetreaddata.c
    boot/libultra/contstartreaddata.c
    boot/libultra/packreaddata.c
    boot/libultra/contramread.c
    boot/libultra/contramwrite.c
    boot/libultra/contpfs_rest.c
    boot/libultra/motor.c
    boot/libultra/pfsallocatefile.c
    boot/libultra/pfschecker.c
    boot/libultra/pfsfilestate.c
    boot/libultra/pfsfreeblocks.c
    boot/libultra/pfsgetstatus.c
    boot/libultra/pfsinitpak.c
    boot/libultra/pfsisplug.c
    boot/libultra/pfsreadwritefile.c
    boot/libultra/pfssearchfile.c
    boot/libultra/crc.c
    boot/libultra/idchecksum.c
    boot/libultra/sumcalc.c
    boot/libultra/createthread.c
    boot/libultra/destroythread.c
    boot/libultra/getthreadpri.c
    boot/libultra/setthreadpri.c
    boot/libultra/startthread.c
    boot/libultra/stopthread.c
    boot/libultra/thread.c
    boot/libultra/yieldthread.c
    boot/libultra/devmgr.c
    boot/libultra/pidma.c
    boot/libultra/epidma.c
    boot/libultra/pirawdma.c
    boot/libultra/epirawdma.c
    boot/libultra/pirawread.c
    boot/libultra/epirawread.c
    boot/libultra/epirawwrite.c
    boot/libultra/pigetstat.c
    boot/libultra/piacs.c
    boot/libultra/cartrominit.c
    boot/libultra/leodiskinit.c
    boot/libultra/leointerrupt.c
    boot/libultra/leoresume.c
    boot/libultra/leoabnormalresume.c
    boot/libultra/si.c
    boot/libultra/siacs.c
    boot/libultra/sirawdma.c
    boot/libultra/sirawread.c
    boot/libultra/sirawwrite.c
    boot/libultra/sp.c
    boot/libultra/spgetstat.c
    boot/libultra/sprawdma.c
    boot/libultra/spsetpc.c
    boot/libultra/spsetstat.c
    boot/libultra/dpctr.c
    boot/libultra/dpsetstat.c
    boot/libultra/ai.c
    boot/libultra/aisetfreq.c
    boot/libultra/aisetnextbuf.c
    boot/libultra/vi.c
    boot/libultra/viblack.c
    boot/libultra/vigetcurrcontext.c
    boot/libultra/visetevent.c
    boot/libultra/visetmode.c
    boot/libultra/visetspecial.c
    boot/libultra/visetxscale.c
    boot/libultra/visetyscale.c
    boot/libultra/viswapbuf.c
    boot/libultra/seteventmesg.c
    boot/libultra/setglobalintmask.c
    boot/libultra/resetglobalintmask.c
  )

  set(MATCHED_C "")
  set(_COMPAT_COUNT 0)
  set(_PATCHED_COUNT 0)
  foreach(_rel IN LISTS _RAW_MATCHED_C)
    if(_rel IN_LIST _EXCLUDED_RELS)
      continue()
    endif()
    if(EXISTS "${_COMPAT_DIR}/${_rel}")
      list(APPEND MATCHED_C "${_COMPAT_DIR}/${_rel}")
      math(EXPR _COMPAT_COUNT "${_COMPAT_COUNT} + 1")
    elseif(_rel IN_LIST _PATCHED_RELS)
      list(APPEND MATCHED_C "${_PATCHED_DECOMP_DIR}/${_rel}")
      math(EXPR _PATCHED_COUNT "${_PATCHED_COUNT} + 1")
    else()
      list(APPEND MATCHED_C "${_ROM_MATCH_SRC}/${_rel}")
    endif()
  endforeach()
  list(LENGTH MATCHED_C _TU_COUNT)
  message(STATUS "RE2 PC_PORT: compiling ${_TU_COUNT} unified retail TUs (${_COMPAT_COUNT} compat overlays, ${_PATCHED_COUNT} feature-patched)")

  if(EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/src/data_symbols.S)
    list(APPEND MATCHED_C ${CMAKE_CURRENT_SOURCE_DIR}/src/data_symbols.S)
  endif()

  add_library(matched_game STATIC ${MATCHED_C})
  target_compile_definitions(matched_game PRIVATE
    PC_PORT=1 RE2_HOST_PC=1 RE2_HOST_PORT=1 RE2_HOST_LP64=1 _LANGUAGE_C MAX_WBITS=14)
  target_include_directories(matched_game PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/../decomp/include
    ${CMAKE_CURRENT_SOURCE_DIR}/../decomp/include/ultralib
    ${CMAKE_CURRENT_SOURCE_DIR}/../decomp/include/ultralib/PR
    ${CMAKE_CURRENT_SOURCE_DIR}/../decomp/include/ultralib/PRinternal
    ${CMAKE_CURRENT_SOURCE_DIR}/../decomp/include/ultralib/internal
    ${CMAKE_CURRENT_SOURCE_DIR}/../decomp/tools/zlib104
    ${CMAKE_CURRENT_SOURCE_DIR}/../decomp
    ${CMAKE_CURRENT_SOURCE_DIR}/include)
  target_compile_options(matched_game PRIVATE
    -std=gnu99 -O2 -fno-strict-aliasing -fwrapv -fno-delete-null-pointer-checks
    -fno-aggressive-loop-optimizations
    -fno-inline -fno-ipa-cp -fno-ipa-sra -fno-peephole2
    -w -Wno-implicit-function-declaration -Wno-int-conversion -Wno-incompatible-pointer-types -Wno-return-type -Wno-implicit-int
    -fno-pie -mcmodel=large
    -include ${CMAKE_CURRENT_SOURCE_DIR}/include/pc_compat_prefix.h)
  # Pin MusyX snd_midictrl.c to -O0 (IJIM/BFN bisected -O2 divergence lesson!)
  set_source_files_properties(
    "${_ROM_MATCH_SRC}/audio/musyx/snd_midictrl.c"
    PROPERTIES COMPILE_OPTIONS "-O0")
  target_link_options(matched_game INTERFACE -no-pie)
  target_link_libraries(matched_game PUBLIC pc_substrate)
endif()

# --- Boot harness (ALL matched functions linked via --whole-archive) -------
if(PC_PORT_MATCHED_SOURCES)
  set(_FN_ALIASES_LD "${CMAKE_CURRENT_SOURCE_DIR}/src/fn_aliases.ld")
  add_executable(pc_port_boot
    src/boot_main.c
    src/loader/pc_asset_endian.c
  )
  target_link_libraries(pc_port_boot PRIVATE
    pc_substrate pc_gfx
    -Wl,--whole-archive matched_game -Wl,--no-whole-archive
    pc_substrate m pthread)
  if(PC_PORT_INTERACTIVE AND TARGET pc_interactive)
    target_compile_definitions(pc_port_boot PRIVATE PC_PORT_INTERACTIVE=1)
    target_link_libraries(pc_port_boot PRIVATE pc_interactive)
  endif()
  target_link_options(pc_port_boot PRIVATE
    -Wl,--wrap=boot_load_main_overlay
    -Wl,-u,__wrap_boot_load_main_overlay
    -Wl,--wrap=mode_ovl_decompress
    -Wl,-u,__wrap_mode_ovl_decompress
    -Wl,--wrap=em_mgr_load_enemy_overlay
    -Wl,-u,__wrap_em_mgr_load_enemy_overlay
    -Wl,--wrap=rom_archive_load_entry
    -Wl,-u,__wrap_rom_archive_load_entry
    -Wl,--wrap=rom_archive_load_entry_sync
    -Wl,-u,__wrap_rom_archive_load_entry_sync
  )
  if(EXISTS "${_FN_ALIASES_LD}")
    target_link_options(pc_port_boot PRIVATE "${_FN_ALIASES_LD}")
  endif()
  if(WIN32)
    target_link_libraries(pc_port_boot PRIVATE winmm)
    target_link_options(pc_port_boot PRIVATE
      -Wl,--image-base,0x00400000
      -Wl,--disable-dynamicbase
      -Wl,--disable-high-entropy-va)
  endif()
  if(PC_PORT_RT64 AND NOT WIN32)
    find_package(X11 REQUIRED)
    target_link_libraries(pc_gfx PRIVATE X11 z)
  endif()
endif()

# --- Unified GUI launcher --------------------------------------------------
if(PC_PORT_INTERACTIVE AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/launcher/re2_launcher.cpp")
  set(_LAUNCHER_IMGUI_DIR "${CMAKE_CURRENT_SOURCE_DIR}/third_party/rt64/src/contrib/imgui")
  add_executable(re2_launcher
    "${CMAKE_CURRENT_SOURCE_DIR}/launcher/re2_launcher.cpp"
    "${_LAUNCHER_IMGUI_DIR}/imgui.cpp"
    "${_LAUNCHER_IMGUI_DIR}/imgui_draw.cpp"
    "${_LAUNCHER_IMGUI_DIR}/imgui_tables.cpp"
    "${_LAUNCHER_IMGUI_DIR}/imgui_widgets.cpp"
    "${_LAUNCHER_IMGUI_DIR}/backends/imgui_impl_sdl3.cpp"
    "${_LAUNCHER_IMGUI_DIR}/backends/imgui_impl_sdlrenderer3.cpp"
  )
  target_include_directories(re2_launcher PRIVATE
    "${_LAUNCHER_IMGUI_DIR}"
    "${_LAUNCHER_IMGUI_DIR}/backends")
  target_compile_features(re2_launcher PRIVATE cxx_std_17)
  target_link_libraries(re2_launcher PRIVATE SDL3::SDL3)
  if(WIN32)
    set_target_properties(re2_launcher PROPERTIES WIN32_EXECUTABLE TRUE)
  else()
    target_link_libraries(re2_launcher PRIVATE pthread)
  endif()
endif()
