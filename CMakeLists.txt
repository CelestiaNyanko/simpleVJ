cmake_minimum_required(VERSION 3.14 FATAL_ERROR)

# Include guards
if(PROJECT_SOURCE_DIR STREQUAL PROJECT_BINARY_DIR)
  message(
    FATAL_ERROR
      "In-source builds not allowed. Please make a new directory (called a build directory) and run CMake from there."
  )
endif()

project ("simpleVJ")

# Add libraries
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/libs)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/libs)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
LINK_DIRECTORIES(${CMAKE_BINARY_DIR}/libs)

include(externals/cpm.cmake)

# add libraries
include(externals/glfw.cmake)
include(externals/imgui.cmake)
include(externals/glm.cmake)
include(externals/kissfft.cmake)

# Add subdirectories
add_subdirectory (core)
add_subdirectory (drives/easyVJ)
add_subdirectory (drives/testDrive1)
add_subdirectory (drives/testDrive2TheBlackhole)