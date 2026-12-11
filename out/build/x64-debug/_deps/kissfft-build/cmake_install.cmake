# Install script for directory: C:/Users/iinya/Projects/Simple VJ software/simpleVJ/out/build/x64-debug/_deps/kissfft-src

# Set the install prefix
if(NOT DEFINED CMAKE_INSTALL_PREFIX)
  set(CMAKE_INSTALL_PREFIX "C:/Users/iinya/Projects/Simple VJ software/simpleVJ/out/install/x64-debug")
endif()
string(REGEX REPLACE "/$" "" CMAKE_INSTALL_PREFIX "${CMAKE_INSTALL_PREFIX}")

# Set the install configuration name.
if(NOT DEFINED CMAKE_INSTALL_CONFIG_NAME)
  if(BUILD_TYPE)
    string(REGEX REPLACE "^[^A-Za-z0-9_]+" ""
           CMAKE_INSTALL_CONFIG_NAME "${BUILD_TYPE}")
  else()
    set(CMAKE_INSTALL_CONFIG_NAME "Debug")
  endif()
  message(STATUS "Install configuration: \"${CMAKE_INSTALL_CONFIG_NAME}\"")
endif()

# Set the component getting installed.
if(NOT CMAKE_INSTALL_COMPONENT)
  if(COMPONENT)
    message(STATUS "Install component: \"${COMPONENT}\"")
    set(CMAKE_INSTALL_COMPONENT "${COMPONENT}")
  else()
    set(CMAKE_INSTALL_COMPONENT)
  endif()
endif()

# Is this installation the result of a crosscompile?
if(NOT DEFINED CMAKE_CROSSCOMPILING)
  set(CMAKE_CROSSCOMPILING "FALSE")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib" TYPE STATIC_LIBRARY FILES "C:/Users/iinya/Projects/Simple VJ software/simpleVJ/out/build/x64-debug/libs/kissfft-float.lib")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/include/kissfft" TYPE FILE FILES
    "C:/Users/iinya/Projects/Simple VJ software/simpleVJ/out/build/x64-debug/_deps/kissfft-src/kiss_fft.h"
    "C:/Users/iinya/Projects/Simple VJ software/simpleVJ/out/build/x64-debug/_deps/kissfft-src/kissfft.hh"
    "C:/Users/iinya/Projects/Simple VJ software/simpleVJ/out/build/x64-debug/_deps/kissfft-src/kiss_fftnd.h"
    "C:/Users/iinya/Projects/Simple VJ software/simpleVJ/out/build/x64-debug/_deps/kissfft-src/kiss_fftndr.h"
    "C:/Users/iinya/Projects/Simple VJ software/simpleVJ/out/build/x64-debug/_deps/kissfft-src/kiss_fftr.h"
    )
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  if(EXISTS "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/cmake/kissfft/kissfft-float-static-targets.cmake")
    file(DIFFERENT _cmake_export_file_changed FILES
         "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/cmake/kissfft/kissfft-float-static-targets.cmake"
         "C:/Users/iinya/Projects/Simple VJ software/simpleVJ/out/build/x64-debug/_deps/kissfft-build/CMakeFiles/Export/94098735959e389eabbc4f7bd7723935/kissfft-float-static-targets.cmake")
    if(_cmake_export_file_changed)
      file(GLOB _cmake_old_config_files "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/cmake/kissfft/kissfft-float-static-targets-*.cmake")
      if(_cmake_old_config_files)
        string(REPLACE ";" ", " _cmake_old_config_files_text "${_cmake_old_config_files}")
        message(STATUS "Old export file \"$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/cmake/kissfft/kissfft-float-static-targets.cmake\" will be replaced.  Removing files [${_cmake_old_config_files_text}].")
        unset(_cmake_old_config_files_text)
        file(REMOVE ${_cmake_old_config_files})
      endif()
      unset(_cmake_old_config_files)
    endif()
    unset(_cmake_export_file_changed)
  endif()
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib/cmake/kissfft" TYPE FILE FILES "C:/Users/iinya/Projects/Simple VJ software/simpleVJ/out/build/x64-debug/_deps/kissfft-build/CMakeFiles/Export/94098735959e389eabbc4f7bd7723935/kissfft-float-static-targets.cmake")
  if(CMAKE_INSTALL_CONFIG_NAME MATCHES "^([Dd][Ee][Bb][Uu][Gg])$")
    file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib/cmake/kissfft" TYPE FILE FILES "C:/Users/iinya/Projects/Simple VJ software/simpleVJ/out/build/x64-debug/_deps/kissfft-build/CMakeFiles/Export/94098735959e389eabbc4f7bd7723935/kissfft-float-static-targets-debug.cmake")
  endif()
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib/cmake/kissfft" TYPE FILE FILES
    "C:/Users/iinya/Projects/Simple VJ software/simpleVJ/out/build/x64-debug/_deps/kissfft-build/kissfft-config.cmake"
    "C:/Users/iinya/Projects/Simple VJ software/simpleVJ/out/build/x64-debug/_deps/kissfft-build/kissfft-config-version.cmake"
    )
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib/pkgconfig" TYPE FILE FILES "C:/Users/iinya/Projects/Simple VJ software/simpleVJ/out/build/x64-debug/_deps/kissfft-build/kissfft-float.pc")
endif()

string(REPLACE ";" "\n" CMAKE_INSTALL_MANIFEST_CONTENT
       "${CMAKE_INSTALL_MANIFEST_FILES}")
if(CMAKE_INSTALL_LOCAL_ONLY)
  file(WRITE "C:/Users/iinya/Projects/Simple VJ software/simpleVJ/out/build/x64-debug/_deps/kissfft-build/install_local_manifest.txt"
     "${CMAKE_INSTALL_MANIFEST_CONTENT}")
endif()
