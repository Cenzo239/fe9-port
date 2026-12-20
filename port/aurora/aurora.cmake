# P4: Aurora (GX -> WebGPU/Dawn -> Metal, SDL3 window), docs/port/P4_GFX.md.
# Included by port/CMakeLists.txt when FE9_AURORA_DIR is set.
#
# Aurora (MIT, github.com/encounter/aurora) is not vendored: the checkout of the RD port
# (`RD decomp/deps/aurora`, commit f77492f with RD's patches port/aurora/patches/*.patch applied
# in its working tree) is built out of tree into this build directory. Its FetchContent
# dependencies are taken from FE9_AURORA_DEPS (an existing `_deps` folder, default the RD
# port's build/port-gfx/_deps) when present, so nothing is downloaded again; SDL3, abseil,
# zstd, sqlite and libpng come from Homebrew.
#
# Symbols that Aurora defines and the PoR host defines too (VI, the render modes of
# gx_min.cpp) or that the game calls with the GameCube ABI (GXTexObj/GXTlutObj handles,
# 3-argument GXSetArray, ...) are renamed to aurora_<name> inside Aurora (aurora_rename.h,
# forced into every Aurora target); the game's reference stays unresolved and gen_data.py
# forwards it to fe9_<name> (port/dol-extra/gx_aurora.cpp), which calls aurora_<name>.
set(FE9_AURORA_DEPS "" CACHE PATH "FetchContent sources of Aurora's dependencies (a _deps folder with <name>-src)")
if(NOT FE9_AURORA_DEPS)
  get_filename_component(_rd "${FE9_AURORA_DIR}/../../fe10-port/build/port-gfx/_deps" ABSOLUTE)
  if(NOT EXISTS "${_rd}")   # Linux machine: the RD port checkout next to the PoR folder
    get_filename_component(_rd "${FE9_AURORA_DIR}/../../../fe10dc-port/build/port-gfx/_deps" ABSOLUTE)
  endif()
  if(NOT EXISTS "${_rd}")
    get_filename_component(_rd "${FE9_AURORA_DIR}/build/_deps" ABSOLUTE)
  endif()
  if(EXISTS "${_rd}")
    set(FE9_AURORA_DEPS "${_rd}")
  endif()
endif()
if(WIN32 AND NOT FE9_AURORA_DEPS)
  # Windows: the RD port's Windows build next to the PoR folder (fe10dc-wintest/fe10dc-main)
  get_filename_component(_rd "${FE9_AURORA_DIR}/../../../../fe10dc-wintest/fe10dc-main/build/port-gfx/_deps" ABSOLUTE)
  if(EXISTS "${_rd}")
    set(FE9_AURORA_DEPS "${_rd}")
  endif()
endif()
set(_fe9_aurora_deps dawn_prebuilt fmt imgui nlohmann_json tracy xxhash)
if(WIN32)
  # Windows has no system packages: SDL3, libpng, zlib, abseil, freetype and sqlite come from
  # Aurora's own FetchContent (prebuilt SDL3 / Dawn)
  list(APPEND _fe9_aurora_deps sdl3_prebuilt png zlib abseil-cpp freetype sqlite3)
endif()
if(FE9_AURORA_DEPS)
  foreach(dep ${_fe9_aurora_deps})
    string(TOUPPER ${dep} DEP)
    if(EXISTS "${FE9_AURORA_DEPS}/${dep}-src" AND NOT FETCHCONTENT_SOURCE_DIR_${DEP})
      set(FETCHCONTENT_SOURCE_DIR_${DEP} "${FE9_AURORA_DEPS}/${dep}-src" CACHE PATH "" FORCE)
    endif()
  endforeach()
endif()

if(APPLE)
  enable_language(OBJC OBJCXX)
endif()
set(AURORA_RVL OFF CACHE BOOL "" FORCE)          # GameCube SDK behaviour
set(AURORA_ENABLE_DVD OFF CACHE BOOL "" FORCE)   # the game's own DVD layer (dvd_dol.cpp)
set(AURORA_ENABLE_CARD OFF CACHE BOOL "" FORCE)  # memory card: P6
set(AURORA_ENABLE_THP OFF CACHE BOOL "" FORCE)
set(AURORA_ENABLE_RMLUI OFF CACHE BOOL "" FORCE)
set(AURORA_ENABLE_EXAMPLES OFF CACHE BOOL "" FORCE)
set(AURORA_ENABLE_TESTS OFF CACHE BOOL "" FORCE)
if(WIN32)
  # LLVM-MinGW (docs/port/WINDOWS.md): Aurora's prebuilt SDL3 and Dawn (D3D12)
  set(AURORA_CACHE_USE_ZSTD OFF CACHE BOOL "" FORCE)
  set(TRACY_ENABLE OFF CACHE BOOL "" FORCE)
else()
  set(AURORA_SDL3_PROVIDER system CACHE STRING "" FORCE)
endif()
add_subdirectory(${FE9_AURORA_DIR} aurora EXCLUDE_FROM_ALL)

set(FE9_AURORA_RENAME ${CMAKE_CURRENT_LIST_DIR}/aurora_rename.h)
foreach(t aurora_core aurora_gx aurora_vi aurora_mtx aurora_gd aurora_pad aurora_si)
  if(TARGET ${t})
    target_compile_options(${t} PRIVATE "SHELL:-include \"${FE9_AURORA_RENAME}\"")
  endif()
endforeach()
set(FE9_AURORA_LIBS aurora::gx aurora::vi aurora::mtx aurora::core)
set(FE9_AURORA_LIB_FILES $<TARGET_FILE:aurora_gx> $<TARGET_FILE:aurora_vi> $<TARGET_FILE:aurora_mtx>
    $<TARGET_FILE:aurora_core> $<TARGET_FILE:imgui>)
# P7 input (dol-extra/input.cpp) calls SDL3 directly: its names count as defined for the stubs
if(WIN32)
  list(APPEND FE9_AURORA_LIB_FILES $<TARGET_LINKER_FILE:${AURORA_SDL3_TARGET}>)
else()
  find_library(FE9_SDL3_DYLIB NAMES SDL3 libSDL3.so.0 HINTS /opt/homebrew/lib /usr/local/lib /usr/lib /usr/lib64)
endif()
if(FE9_SDL3_DYLIB)
  list(APPEND FE9_AURORA_LIB_FILES ${FE9_SDL3_DYLIB})
endif()
