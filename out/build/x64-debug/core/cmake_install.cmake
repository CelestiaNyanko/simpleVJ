# Install script for directory: C:/Users/iinya/Projects/Simple VJ software/simpleVJ/core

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
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib" TYPE STATIC_LIBRARY FILES "C:/Users/iinya/Projects/Simple VJ software/simpleVJ/out/build/x64-debug/libs/core.lib")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  include("C:/Users/iinya/Projects/Simple VJ software/simpleVJ/out/build/x64-debug/core/CMakeFiles/core.dir/install-cxx-module-bmi-Debug.cmake" OPTIONAL)
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/include/core" TYPE FILE FILES
    "C:/Users/iinya/Projects/Simple VJ software/simpleVJ/core/CShade/AudioAccumulator.h"
    "C:/Users/iinya/Projects/Simple VJ software/simpleVJ/core/CShade/Image.h"
    "C:/Users/iinya/Projects/Simple VJ software/simpleVJ/core/CShade/MeshUtils.h"
    "C:/Users/iinya/Projects/Simple VJ software/simpleVJ/core/CShade/Shader.h"
    "C:/Users/iinya/Projects/Simple VJ software/simpleVJ/core/CShade/UtilsTRS.hpp"
    "C:/Users/iinya/Projects/Simple VJ software/simpleVJ/core/CShade/Vertex.h"
    "C:/Users/iinya/Projects/Simple VJ software/simpleVJ/core/externalLibs/glad.h"
    "C:/Users/iinya/Projects/Simple VJ software/simpleVJ/core/externalLibs/stb_image.h"
    )
endif()

string(REPLACE ";" "\n" CMAKE_INSTALL_MANIFEST_CONTENT
       "${CMAKE_INSTALL_MANIFEST_FILES}")
if(CMAKE_INSTALL_LOCAL_ONLY)
  file(WRITE "C:/Users/iinya/Projects/Simple VJ software/simpleVJ/out/build/x64-debug/core/install_local_manifest.txt"
     "${CMAKE_INSTALL_MANIFEST_CONTENT}")
endif()
