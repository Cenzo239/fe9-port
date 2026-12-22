# nod (github.com/encounter/nod, MIT / Apache-2.0): reads compressed disc images (CISO, GCZ, RVZ,
# WIA) for dol-extra/disc_image.cpp and the mod builder (tools/mods/gcdisc.py loads the same
# library). The project's prebuilt shared library, pinned by SHA-256. Included by CMakeLists.txt
# for fe9_host; sets FE9_NOD, and defines the target fe9_nod when it is on.
#
# An unpacked package can be given with -DFETCHCONTENT_SOURCE_DIR_FE9_NOD=<folder>.
option(FE9_NOD "read compressed disc images through nod" ON)
set(FE9_NOD_VERSION v2.0.0-alpha.12)
set(_nod_arch "${CMAKE_SYSTEM_PROCESSOR}")
if(APPLE AND CMAKE_OSX_ARCHITECTURES)
  set(_nod_arch "${CMAKE_OSX_ARCHITECTURES}")
endif()
set(_nod_pkg)
if(APPLE AND _nod_arch STREQUAL "arm64")
  set(_nod_pkg macos-arm64)
  set(_nod_sha 00c0625f0061b1d5c2211504bc971bd0740092d4018098f541f1941f2ac38b7d)
elseif(WIN32 AND _nod_arch MATCHES "^(AMD64|x86_64)$")
  set(_nod_pkg windows-x86_64)
  set(_nod_sha c9dfecf8e52066a5222f3cb1cad18d0740c958ce65bf60cb84e780a3856ed881)
elseif(CMAKE_SYSTEM_NAME STREQUAL "Linux" AND _nod_arch STREQUAL "x86_64")
  set(_nod_pkg linux-x86_64)
  set(_nod_sha 920adb1d2386c8728e0521f8d52809057c04bd46913433a0000ee0931d08d69f)
endif()
if(FE9_NOD AND NOT _nod_pkg)
  message(WARNING "no nod package for ${CMAKE_SYSTEM_NAME} ${_nod_arch}: only plain .iso / .gcm images will open")
  set(FE9_NOD OFF)
endif()
if(FE9_NOD)
  include(FetchContent)
  FetchContent_Declare(fe9_nod
    URL https://github.com/encounter/nod/releases/download/${FE9_NOD_VERSION}/libnod-${_nod_pkg}.tar.gz
    URL_HASH SHA256=${_nod_sha}
    DOWNLOAD_EXTRACT_TIMESTAMP FALSE)
  FetchContent_MakeAvailable(fe9_nod)
  add_library(fe9_nod SHARED IMPORTED)
  set_target_properties(fe9_nod PROPERTIES INTERFACE_INCLUDE_DIRECTORIES ${fe9_nod_SOURCE_DIR}/include)
  if(WIN32)
    set_target_properties(fe9_nod PROPERTIES IMPORTED_LOCATION ${fe9_nod_SOURCE_DIR}/bin/nod.dll
                          IMPORTED_IMPLIB ${fe9_nod_SOURCE_DIR}/lib/nod.lib)
  elseif(APPLE)
    # the package's install name is a path of its build machine: a copy with an @rpath name
    # (tools/macos/bundle_dylibs.py resolves it through fe9_host's rpath), signed ad hoc again
    # because the change invalidates the signature
    set(_nod_lib ${CMAKE_CURRENT_BINARY_DIR}/nod/libnod.dylib)
    if(NOT EXISTS ${_nod_lib})
      file(COPY ${fe9_nod_SOURCE_DIR}/lib/libnod.dylib DESTINATION ${CMAKE_CURRENT_BINARY_DIR}/nod)
      execute_process(COMMAND install_name_tool -id @rpath/libnod.dylib ${_nod_lib} COMMAND_ERROR_IS_FATAL ANY)
      execute_process(COMMAND codesign -f -s - ${_nod_lib} COMMAND_ERROR_IS_FATAL ANY)
    endif()
    set_target_properties(fe9_nod PROPERTIES IMPORTED_LOCATION ${_nod_lib} IMPORTED_SONAME @rpath/libnod.dylib)
  else()
    # no SONAME in the package: linked by name, found through the rpath. A copy inside the build
    # folder, and CMakeLists.txt sets BUILD_RPATH_USE_ORIGIN: the rpath is relative ($ORIGIN), so
    # no path of the build machine gets into a release (tools/windows/check_paths.py)
    file(COPY ${fe9_nod_SOURCE_DIR}/lib/libnod.so DESTINATION ${CMAKE_CURRENT_BINARY_DIR}/nod)
    set_target_properties(fe9_nod PROPERTIES IMPORTED_LOCATION ${CMAKE_CURRENT_BINARY_DIR}/nod/libnod.so IMPORTED_NO_SONAME TRUE)
  endif()
endif()
