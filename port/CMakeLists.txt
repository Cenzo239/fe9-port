# Native host build of the PoR game code (docs/PORT_PLAN.md; RD port fe10-decomp port/CMakeLists.txt).
# P2: the whole game linked natively (fe9_host). Configure through tools/port/host_build.sh:
#   cmake -S port -B build/port-host -G Ninja -DFE9_HOST=ON -DFE9_HOST_SOURCES_FILE=<sources.cmake>
# Options: -DFE9_SANITIZE=ON  (AddressSanitizer + UndefinedBehaviorSanitizer)
#          -DFE9_WIN_BASE=0x...  host address of the 4 GB game window (default fe9/host.h)
cmake_minimum_required(VERSION 3.20)
project(fe9_port C CXX)

set(CMAKE_C_STANDARD 99)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
get_filename_component(FE9_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/.." ABSOLUTE)
find_package(Python3 REQUIRED COMPONENTS Interpreter)
option(FE9_SANITIZE "build with -fsanitize=address,undefined" OFF)

# Optimised, no strict aliasing, wrapping signed overflow.
# char is signed on Apple arm64, as with MWCC (no -char unsigned in configure.py).
set(FE9_COMMON -O2 -g -fno-strict-aliasing -fwrapv -fno-exceptions)
if(FE9_SANITIZE)
  # -fsanitize-recover: ASAN_OPTIONS=halt_on_error=0 / UBSAN_OPTIONS=halt_on_error=0 log every
  # report and keep going (soak runs, P3_STUBS round 18); the default still stops at the first one
  list(APPEND FE9_COMMON -fsanitize=address,undefined -fno-omit-frame-pointer -fsanitize-recover=address,undefined)
  add_link_options(-fsanitize=address,undefined)
endif()

# MWCC dialect for the game sources: MS extensions (pointer truncation casts are
# warnings, not errors), the compat header (TARGET_PC=1), no RTTI (MWCC -RTTI off).
# Keep in sync with GAME_FLAGS in tools/port/host_sources.py.
# -funsigned-char: MWCC builds the game with `-char unsigned` (configure.py). -DNO_ANSI_KEYWORDS:
# with -fms-compatibility a C TU has no __STDC__, and the SDK's sys/cdefs.h then defines
# `signed` away (`#define signed __signed`), so `typedef signed char s8` became plain char:
# with -funsigned-char every s8 of the C TUs turned unsigned (the save code then failed).
set(FE9_GAME_FLAGS ${FE9_COMMON} -funsigned-char -DNO_ANSI_KEYWORDS -fms-extensions -fms-compatibility -include mwcc_compat.h -DVERSION_GFEE01
    -Wno-unknown-pragmas -Wno-deprecated-non-prototype -Wno-microsoft-cast
    -Wno-int-conversion -Wno-incompatible-pointer-types -Wno-implicit-function-declaration
    -Wno-return-type -Wno-main-return-type -Wno-pointer-sign -Wno-register
    -Wno-incompatible-library-redeclaration -Wno-comment
    -Wpointer-to-int-cast -Wint-to-pointer-cast -Wvoid-pointer-to-int-cast)

# Linux x86-64 (docs/port/LINUX.md): ELF, the RD port's Windows/Linux memory model (window at 0,
# executable linked at 0x40000000) and its fault emulation with Zydis (dol-extra/os_x64.cpp)
# Windows x64 (docs/port/WINDOWS.md): the same model on PE/COFF with LLVM-MinGW (clang + lld);
# FE9_X64 is set for both, FE9_LINUX / FE9_WIN for what differs.
if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
  set(FE9_LINUX ON)
elseif(WIN32)
  set(FE9_WIN ON)
endif()
if(FE9_LINUX OR FE9_WIN)
  set(FE9_X64 ON)
  # -fno-strict-return: a function that runs off its end without a value returns, as on the
  # GameCube (clang puts a trap there in C++). -fno-delete-null-pointer-checks: NULL is readable
  # on the GameCube; without it clang may drop NULL checks that follow an access.
  # -mavx: x86-64 assumes 16-byte alignment for arrays of 16 bytes and more, also for an extern
  # declaration, so clang used aligned SSE (movdqa, por m128) on game data that the GameCube placed
  # at 4/8-byte aligned addresses (#GP faults). VEX-encoded instructions take unaligned memory
  # operands (and clang picks vmovups), so the game code needs an AVX CPU (2011 on).
  list(APPEND FE9_GAME_FLAGS -mavx -mfma -ffp-contract=on)
  # distribution clang (Arch, Fedora, Ubuntu) turns on -fstack-protector-strong by default; the
  # macOS build has no stack canaries, and decomp structs smaller than what the callee writes
  # (fn_800D75FC's String locals) would abort the battle setup
  option(FE9_STACK_CHECK "diagnostic: canaries in every game function (names the one whose frame is overrun)" OFF)
  if(FE9_STACK_CHECK)
    list(APPEND FE9_GAME_FLAGS -fstack-protector-all)
  else()
    list(APPEND FE9_GAME_FLAGS -fno-stack-protector)
  endif()
  if(FE9_WIN)
    # -fms-compatibility on a MinGW target: __GNUC__ is needed by the MinGW headers (RD port)
    list(APPEND FE9_GAME_FLAGS -fgnuc-version=4.2.1)
  else()
    list(APPEND FE9_GAME_FLAGS -fms-compatibility-version=19)
  endif()
  list(APPEND FE9_GAME_FLAGS -fno-strict-return -fno-delete-null-pointer-checks -Wno-ignored-attributes)
  include(FetchContent)
  set(ZYDIS_BUILD_TOOLS OFF CACHE BOOL "" FORCE)
  set(ZYDIS_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
  set(ZYDIS_BUILD_MAN OFF CACHE BOOL "" FORCE)
  set(ZYDIS_BUILD_DOXYGEN OFF CACHE BOOL "" FORCE)
  set(ZYDIS_BUILD_TESTS OFF CACHE BOOL "" FORCE)
  set(ZYDIS_BUILD_SHARED_LIB OFF CACHE BOOL "" FORCE)
  set(ZYCORE_BUILD_SHARED_LIB OFF CACHE BOOL "" FORCE)
  # an existing Zydis checkout (the RD port's build next to the PoR folder) saves the download
  get_filename_component(_fe9_zydis "${FE9_ROOT}/../../fe10dc-port/build/port-gfx/_deps/zydis-src" ABSOLUTE)
  if(FE9_WIN AND NOT EXISTS "${_fe9_zydis}")
    get_filename_component(_fe9_zydis "${FE9_ROOT}/../../fe10dc-wintest/fe10dc-main/build/port-gfx/_deps/zydis-src" ABSOLUTE)
  endif()
  if(EXISTS "${_fe9_zydis}/CMakeLists.txt" AND NOT FETCHCONTENT_SOURCE_DIR_ZYDIS)
    set(FETCHCONTENT_SOURCE_DIR_ZYDIS "${_fe9_zydis}" CACHE PATH "" FORCE)
  endif()
  FetchContent_Declare(Zydis GIT_REPOSITORY https://github.com/zyantific/zydis.git GIT_TAG v4.1.0 GIT_SHALLOW TRUE)
  FetchContent_MakeAvailable(Zydis)
  if(FE9_LINUX)
    set_target_properties(Zydis Zycore PROPERTIES POSITION_INDEPENDENT_CODE ON)
  endif()
  get_filename_component(_fe9_cc_dir "${CMAKE_C_COMPILER}" DIRECTORY)
  find_program(FE9_NM_EXE NAMES llvm-nm nm HINTS "${_fe9_cc_dir}")
  find_program(FE9_OBJCOPY_EXE NAMES llvm-objcopy objcopy HINTS "${_fe9_cc_dir}")
  if(FE9_WIN)
    set(_fe9_os windows)
  else()
    set(_fe9_os linux)
  endif()
  set(FE9_LINUX_LINK_ENV ${CMAKE_COMMAND} -E env "FE9_CC=${CMAKE_C_COMPILER}" "FE9_NM=${FE9_NM_EXE}"
      "FE9_OBJCOPY=${FE9_OBJCOPY_EXE}" "FE9_TARGET_OS=${_fe9_os}" "FE9_WIN_BASE=0")
  # the executable sits below 4 GB at a fixed address (fe9/host.h FE9_LOWWIN)
  if(FE9_WIN)
    # PE: high-entropy VA, so that stacks, heaps and other programs' DLLs (the Steam overlay) go
    # above 4 GB and leave the game's fixed addresses free. Windows honours it only together with
    # a dynamic base; it then moves the image by at most 16 MB around its base, which stays inside
    # 0x40000000-0x48000000 (os_x64.cpp, gx_aurora.cpp), see docs/port/WINDOWS.md.
    set(FE9_LINUX_LINK_OPTS -fuse-ld=lld -Wl,--image-base,0x44000000 -Wl,--dynamicbase
        -Wl,--high-entropy-va -Wl,--stack,8388608)
  else()
    set(FE9_LINUX_LINK_OPTS -fuse-ld=lld -no-pie -Wl,--image-base=0x40000000 -rdynamic)
  endif()
  # C library functions game code calls with pointer arguments: sign-extended GameCube pointers
  # zero-extended first (dol-extra/os_x64.cpp __wrap_*)
  foreach(fn memcpy memmove memset memcmp strcpy strncpy strcat strcmp strncmp strlen strchr strrchr
             strtoul wcslen vsnprintf snprintf)
    list(APPEND FE9_LINUX_LINK_OPTS "-Wl,--wrap=${fn}")
  endforeach()
endif()

# ---------------------------------------------------------------------------------------
# P2: the whole game linked natively (fe9_host). Off by default (the M1 target, when it
# exists, stays as it is); tools/port/host_build.sh configures build/port-host with
#   -DFE9_HOST=ON -DFE9_HOST_SOURCES_FILE=<sources.cmake from tools/port/host_sources.py>
# See docs/port/P2_LINK.md.
# ---------------------------------------------------------------------------------------
# P5 audio layer (port/dol-extra, docs/port/P5_AUDIO.md): part of fe9_host's runtime, and
# fe9_ax_test, a standalone check of the mixer without the game (synthetic AX command
# lists -> WAV): cmake -S port -B build/port-audio -G Ninja && ninja -C build/port-audio fe9_ax_test
set(FE9_AUDIO_SOURCES dol-extra/dsp_ax.cpp dol-extra/aram.cpp dol-extra/ai.cpp dol-extra/snd_output.cpp)
set(FE9_AUDIO_LIBS)
if(APPLE)
  set(FE9_AUDIO_LIBS "-framework AudioToolbox" "-framework CoreFoundation")
endif()
if(FE9_LINUX)
  find_package(SDL3 REQUIRED CONFIG)   # snd_output.cpp: SDL3 audio stream
endif()
if(FE9_X64)
  set(FE9_AUDIO_LIBS $<TARGET_NAME_IF_EXISTS:SDL3::SDL3>)   # Windows: Aurora's prebuilt SDL3; none in a build without Aurora (fe9_disc_test)
endif()
add_executable(fe9_ax_test EXCLUDE_FROM_ALL tools/ax_test.cpp ${FE9_AUDIO_SOURCES})
target_include_directories(fe9_ax_test PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_compile_options(fe9_ax_test PRIVATE ${FE9_COMMON} -DTARGET_PC=1 -fno-rtti -Wall)
target_link_libraries(fe9_ax_test PRIVATE ${FE9_AUDIO_LIBS})

# P6 memory card (docs/port/P6_CARD.md): fe9_card_test checks dol-extra/card_dol.cpp without
# the game: cmake -S port -B build/port-card -G Ninja && ninja -C build/port-card fe9_card_test
add_executable(fe9_card_test EXCLUDE_FROM_ALL tools/card_test.cpp dol-extra/card_dol.cpp dol-extra/save_fmt.cpp)
target_include_directories(fe9_card_test PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_compile_options(fe9_card_test PRIVATE ${FE9_COMMON} -DTARGET_PC=1 -fno-rtti -Wall)
# save_fmt.cpp's FE9_SAVE_SELFTEST calls game functions that only fe9_host has (never reached here)
if(APPLE)
  target_link_options(fe9_card_test PRIVATE -Wl,-undefined,dynamic_lookup)
else()
  target_link_options(fe9_card_test PRIVATE -Wl,--unresolved-symbols=ignore-all)
endif()

# fe9_disc_test checks dol-extra/disc_image.cpp without the game (tools/port/test_disc_formats.py):
#   cmake -S port -B build/port-disc -G Ninja -DFE9_DISC_TEST=ON && ninja -C build/port-disc fe9_disc_test
option(FE9_DISC_TEST "the target fe9_disc_test" OFF)
if(FE9_DISC_TEST)
  include(nod.cmake)
  add_executable(fe9_disc_test EXCLUDE_FROM_ALL tools/disc_test.cpp dol-extra/disc_image.cpp)
  if(FE9_WIN)
    enable_language(RC)
    target_sources(fe9_disc_test PRIVATE dol-extra/win_posix.cpp dol-extra/fe9.rc)   # fe9.rc: UTF-8 arguments, as fe9_host
    target_include_directories(fe9_disc_test BEFORE PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include/win)
    target_link_libraries(fe9_disc_test PRIVATE dbghelp)
  endif()
  target_include_directories(fe9_disc_test PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
  target_compile_options(fe9_disc_test PRIVATE ${FE9_COMMON} -fno-rtti -Wall)
  if(FE9_NOD)
    target_compile_definitions(fe9_disc_test PRIVATE FE9_NOD=1)
    target_link_libraries(fe9_disc_test PRIVATE fe9_nod)
  endif()
endif()

# P4 graphics (docs/port/P4_GFX.md): -DFE9_AURORA_DIR=<Aurora checkout> builds Aurora and the
# GX layer (dol-extra/gx_aurora.cpp); fe9_gx_test is a standalone check without the game:
#   cmake -S port -B build/port-aurora -G Ninja -DFE9_AURORA_DIR=... && ninja -C build/port-aurora fe9_gx_test
set(FE9_AURORA_DIR "" CACHE PATH "Aurora checkout (GX/VI on WebGPU/Metal); empty: inert GX stubs")
set(FE9_GFX_SOURCES dol-extra/gx_aurora.cpp dol-extra/side_pattern.cpp dol-extra/input.cpp dol-extra/mods.cpp dol-extra/modbuild.cpp dol-extra/hdpack.cpp dol-extra/setup.cpp dol-extra/gamemenu.cpp
    dol-extra/savetransfer.cpp dol-extra/checkpointmenu.cpp dol-extra/update.cpp)
if(FE9_AURORA_DIR)
  include(aurora/aurora.cmake)
  add_library(fe9_gfx OBJECT ${FE9_GFX_SOURCES})
  set_target_properties(fe9_gfx PROPERTIES CXX_STANDARD 20)
  target_compile_options(fe9_gfx PRIVATE ${FE9_COMMON} -fno-rtti "SHELL:-include \"${FE9_AURORA_RENAME}\"")
  if(FE9_WIN)
    target_include_directories(fe9_gfx BEFORE PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include/win)
  endif()
  target_include_directories(fe9_gfx PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
  target_link_libraries(fe9_gfx PRIVATE ${FE9_AURORA_LIBS})
  add_executable(fe9_gx_test EXCLUDE_FROM_ALL tools/gx_test.cpp $<TARGET_OBJECTS:fe9_gfx>)
  set_target_properties(fe9_gx_test PROPERTIES CXX_STANDARD 20)
  target_compile_options(fe9_gx_test PRIVATE ${FE9_COMMON} "SHELL:-include \"${FE9_AURORA_RENAME}\"")
  target_include_directories(fe9_gx_test PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
  target_link_libraries(fe9_gx_test PRIVATE ${FE9_AURORA_LIBS})
endif()

option(FE9_HOST "build fe9_host: all game code + generated data + stubs" OFF)
set(FE9_WIN_BASE "" CACHE STRING "host address of the 4 GB game window (empty: 0x500000000000, fe9/host.h)")
if(FE9_HOST)
  if(NOT FE9_HOST_SOURCES_FILE)
    message(FATAL_ERROR "FE9_HOST needs -DFE9_HOST_SOURCES_FILE=... (tools/port/host_sources.py)")
  endif()
  include(${FE9_HOST_SOURCES_FILE})
  # every compilable src/game and src/fepor file (units, merged copies, wip/); duplicates are
  # resolved at link prep (host_link.py)
  add_library(fe9_game_all OBJECT ${FE9_HOST_SOURCES})
  target_include_directories(fe9_game_all PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
  # zero-initialised globals in __data, not zerofill: ld64 ignores N_WEAK_DEF on zerofill
  # (__common) symbols, and host_link.py resolves duplicate definitions by weakening.
  # -Wno-#warnings: -fms-compatibility leaves __GNUC__ undefined, so the SDK's sys/cdefs.h
  # warns "Unsupported compiler detected" in every file
  target_compile_options(fe9_game_all PRIVATE ${FE9_GAME_FLAGS} -fno-zero-initialized-in-bss "-Wno-#warnings"
                         $<$<COMPILE_LANGUAGE:CXX>:-fno-rtti>)
  # per source: include paths of its MWCC flag group (game / fepor / fepor_new), the
  # directory of a cxx_wrap.py source, -Dmain=fe9_game_main
  foreach(e ${FE9_HOST_FILE_OPTS})
    string(REPLACE "|" ";" parts "${e}")
    list(GET parts 0 f)
    list(SUBLIST parts 1 -1 opts)
    set_source_files_properties(${f} TARGET_DIRECTORY fe9_game_all PROPERTIES COMPILE_OPTIONS "${opts}")
  endforeach()

  # host runtime (port/dol-extra). Files of other work streams (snd_*, aram*, ...) are added
  # by name when they are ready.
  set(FE9_DOL_EXTRA dol-extra/os_min.cpp dol-extra/host_main.cpp dol-extra/os_dol.cpp
      dol-extra/disc_image.cpp dol-extra/dvd_dol.cpp dol-extra/card_dol.cpp dol-extra/save_fmt.cpp dol-extra/gx_min.cpp dol-extra/pad_dol.cpp
      dol-extra/formats.cpp dol-extra/app_mac.cpp dol-extra/dol_data.cpp dol-extra/msl_host.cpp dol-extra/thp_host.cpp
      dol-extra/ai_data.cpp dol-extra/heapmon.cpp dol-extra/gameplay.cpp dol-extra/rewind.cpp dol-extra/restart.cpp dol-extra/checkpoints.cpp
      dol-extra/battlemodels.cpp dol-extra/mouse.cpp dol-extra/crashreport.cpp)
  if(FE9_X64)
    list(APPEND FE9_DOL_EXTRA dol-extra/os_x64.cpp)
  endif()
  if(FE9_WIN)
    list(APPEND FE9_DOL_EXTRA dol-extra/win_posix.cpp)   # dlfcn / execinfo / pread (include/win)
  endif()
  add_library(fe9_host_rt OBJECT ${FE9_DOL_EXTRA})
  # the release's number (docs/port/UPDATE.md): the updater compares it with the releases on GitHub
  file(STRINGS version.txt FE9_VERSION LIMIT_COUNT 1)
  set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/version.txt)
  set_source_files_properties(dol-extra/host_main.cpp PROPERTIES COMPILE_DEFINITIONS "FE9_VERSION=\"${FE9_VERSION}\"")
  if(FE9_WIN)   # POSIX gap headers (dlfcn.h, execinfo.h, unistd.h wrapper) before the system ones
    target_include_directories(fe9_host_rt BEFORE PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include/win)
  endif()
  target_include_directories(fe9_host_rt PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
  target_compile_options(fe9_host_rt PRIVATE ${FE9_COMMON} -DTARGET_PC=1 -fno-rtti)
  if(FE9_X64)
    target_link_libraries(fe9_host_rt PRIVATE Zydis SDL3::SDL3)   # os_x64.cpp, snd_output / app dialogs
  endif()
  # P5 audio: DSP mailbox + AX ucode HLE, ARAM/ARQ, AI, output (docs/port/P5_AUDIO.md)
  target_sources(fe9_host_rt PRIVATE ${FE9_AUDIO_SOURCES} dol-extra/musyx_fx.cpp dol-extra/musyx_data.cpp)
  # P4 graphics (docs/port/P4_GFX.md): Aurora's libraries count as defined for the stub
  # generator (SDK names it has resolve to it; gx_aurora.cpp fe9_<name> shims for the rest)
  set(FE9_GFX_OBJECTS)
  set(FE9_EXTERN_LIBS)
  if(FE9_AURORA_DIR)
    target_compile_definitions(fe9_host_rt PRIVATE FE9_AURORA=1)
    set(FE9_GFX_OBJECTS $<TARGET_OBJECTS:fe9_gfx>)
    set(FE9_EXTERN_LIBS --extern-libs ${FE9_AURORA_LIB_FILES})
  endif()
  if(FE9_X64)
    if(FE9_EXTERN_LIBS)
      list(APPEND FE9_EXTERN_LIBS $<TARGET_FILE:Zydis> $<TARGET_FILE:Zycore>)
    else()
      set(FE9_EXTERN_LIBS --extern-libs $<TARGET_FILE:Zydis> $<TARGET_FILE:Zycore>)
    endif()
  endif()

  # compressed disc images (dol-extra/disc_image.cpp)
  include(nod.cmake)
  if(FE9_NOD)
    target_compile_definitions(fe9_host_rt PRIVATE FE9_NOD=1)
    target_link_libraries(fe9_host_rt PRIVATE fe9_nod)
    if(NOT FE9_EXTERN_LIBS)
      set(FE9_EXTERN_LIBS --extern-libs)
    endif()
    list(APPEND FE9_EXTERN_LIBS $<TARGET_LINKER_FILE:fe9_nod>)
  endif()

  set(HGEN ${CMAKE_CURRENT_BINARY_DIR}/hostgen)
  file(GENERATE OUTPUT ${HGEN}/game_objects.txt CONTENT "$<JOIN:$<TARGET_OBJECTS:fe9_game_all>,\n>\n")
  # FE9_DATA_EMBED (gen_data.py, docs/port/RELEASE.md) comes from the environment: a stamp that
  # changes with it makes a switch between embedded and from-disc data regenerate host_data.c
  if("$ENV{FE9_DATA_EMBED}" STREQUAL "")
    set(FE9_DATA_MODE disc)
  else()
    set(FE9_DATA_MODE embed)
  endif()
  file(CONFIGURE OUTPUT ${HGEN}/data_mode.txt CONTENT "${FE9_DATA_MODE}\n")
  set(FE9_LINK_ENV)
  if(FE9_WIN_BASE)
    # game window address (fe9/host.h; gen_data.py reads it from the environment)
    set(FE9_LINK_ENV ${CMAKE_COMMAND} -E env FE9_WIN_BASE=${FE9_WIN_BASE})
    target_compile_definitions(fe9_host_rt PRIVATE FE9_WIN_BASE=${FE9_WIN_BASE}ull)
  endif()
  if(FE9_X64)
    set(FE9_LINK_ENV ${FE9_LINUX_LINK_ENV})
  endif()
  set(FE9_COVERAGE)   # the C file of each non-exact function (tools/c_coverage.py)
  if(EXISTS ${FE9_ROOT}/build/c_coverage.json)
    set(FE9_COVERAGE ${FE9_ROOT}/build/c_coverage.json)
  endif()
  add_custom_command(
    OUTPUT ${HGEN}/objects.txt ${HGEN}/exports.ver ${HGEN}/host_data.c ${HGEN}/host_stubs.c ${HGEN}/link_report.txt
    COMMAND ${FE9_LINK_ENV} ${Python3_EXECUTABLE} -I ${FE9_ROOT}/tools/port/host_link.py
            --objects-list ${HGEN}/game_objects.txt --out-dir ${HGEN}
            --host $<TARGET_OBJECTS:fe9_host_rt> ${FE9_GFX_OBJECTS} ${FE9_EXTERN_LIBS}
    DEPENDS $<TARGET_OBJECTS:fe9_game_all> $<TARGET_OBJECTS:fe9_host_rt> ${FE9_GFX_OBJECTS}
            ${HGEN}/game_objects.txt ${HGEN}/data_mode.txt
            ${FE9_ROOT}/tools/port/host_link.py ${FE9_ROOT}/tools/port/gen_data.py
            ${FE9_ROOT}/tools/port/data_layouts.txt ${FE9_COVERAGE}
    COMMAND_EXPAND_LISTS
    COMMENT "Selecting definitions, generating game data and stubs (host_link.py)")
  add_custom_target(fe9_host_prep DEPENDS ${HGEN}/objects.txt)
  add_library(fe9_host_gen OBJECT ${HGEN}/host_data.c ${HGEN}/host_stubs.c)
  target_compile_options(fe9_host_gen PRIVATE ${FE9_COMMON} -Wno-pointer-to-int-cast -Wno-incompatible-library-redeclaration
                         -Wno-builtin-requires-header)

  add_executable(fe9_host $<TARGET_OBJECTS:fe9_host_rt> $<TARGET_OBJECTS:fe9_host_gen> ${FE9_GFX_OBJECTS})
  target_link_libraries(fe9_host PRIVATE ${FE9_AUDIO_LIBS})
  if(FE9_AURORA_DIR)
    target_link_libraries(fe9_host PRIVATE ${FE9_AURORA_LIBS})
    add_dependencies(fe9_host_prep aurora_gx aurora_vi aurora_mtx aurora_core imgui)
  endif()
  if(FE9_NOD)
    target_link_libraries(fe9_host PRIVATE fe9_nod)
    if(FE9_LINUX)
      set_target_properties(fe9_host PROPERTIES BUILD_RPATH_USE_ORIGIN TRUE)   # nod.cmake
    endif()
  endif()
  add_dependencies(fe9_host fe9_host_prep)
  if(FE9_WIN)
    # the process code page is UTF-8 (paths with umlauts in fopen, getenv, argv)
    enable_language(RC)
    target_sources(fe9_host PRIVATE dol-extra/fe9.rc)
    set_source_files_properties(dol-extra/fe9.rc PROPERTIES
                                OBJECT_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/dol-extra/fe9.manifest)
    # a response file (host_link.py), the fixed image base; no export list on PE (the
    # executable exports nothing, so DLLs never bind to the game's C library names)
    target_link_options(fe9_host PRIVATE "@${HGEN}/objects.txt" ${FE9_LINUX_LINK_OPTS})
    target_link_libraries(fe9_host PRIVATE Zydis SDL3::SDL3 dbghelp winmm ole32 shell32 comdlg32 user32 synchronization)
  elseif(FE9_LINUX)
    # a response file with quoted paths (the checkout path has a space); string literals are
    # made writable at start (os_min.cpp rodataWritable)
    target_link_options(fe9_host PRIVATE "@${HGEN}/objects.txt" ${FE9_LINUX_LINK_OPTS}
                        "-Wl,--version-script=${HGEN}/exports.ver")
    target_link_libraries(fe9_host PRIVATE Zydis SDL3::SDL3 dl pthread)
  else()
  # relative to the build directory (the checkout path has a space); the link runs there
  target_link_options(fe9_host PRIVATE -Wl,-filelist,hostgen/objects.txt)
  # string literals writable, as in the GameCube .data: the file manager lower-cases names in
  # place (fn_8005D330 on "Mess/videomode.m"); __TEXT is never writable on macOS
  target_link_options(fe9_host PRIVATE -Wl,-rename_section,__TEXT,__cstring,__DATA,__cstring)
  endif()
  set_target_properties(fe9_host PROPERTIES LINK_DEPENDS ${HGEN}/objects.txt)
endif()
