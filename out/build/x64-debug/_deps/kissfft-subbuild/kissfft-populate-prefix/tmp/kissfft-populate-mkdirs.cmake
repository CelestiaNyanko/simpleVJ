# Distributed under the OSI-approved BSD 3-Clause License.  See accompanying
# file LICENSE.rst or https://cmake.org/licensing for details.

cmake_minimum_required(VERSION ${CMAKE_VERSION}) # this file comes with cmake

# If CMAKE_DISABLE_SOURCE_CHANGES is set to true and the source directory is an
# existing directory in our source tree, calling file(MAKE_DIRECTORY) on it
# would cause a fatal error, even though it would be a no-op.
if(NOT EXISTS "C:/Users/iinya/Projects/Simple VJ software/simpleVJ/out/build/x64-debug/_deps/kissfft-src")
  file(MAKE_DIRECTORY "C:/Users/iinya/Projects/Simple VJ software/simpleVJ/out/build/x64-debug/_deps/kissfft-src")
endif()
file(MAKE_DIRECTORY
  "C:/Users/iinya/Projects/Simple VJ software/simpleVJ/out/build/x64-debug/_deps/kissfft-build"
  "C:/Users/iinya/Projects/Simple VJ software/simpleVJ/out/build/x64-debug/_deps/kissfft-subbuild/kissfft-populate-prefix"
  "C:/Users/iinya/Projects/Simple VJ software/simpleVJ/out/build/x64-debug/_deps/kissfft-subbuild/kissfft-populate-prefix/tmp"
  "C:/Users/iinya/Projects/Simple VJ software/simpleVJ/out/build/x64-debug/_deps/kissfft-subbuild/kissfft-populate-prefix/src/kissfft-populate-stamp"
  "C:/Users/iinya/Projects/Simple VJ software/simpleVJ/out/build/x64-debug/_deps/kissfft-subbuild/kissfft-populate-prefix/src"
  "C:/Users/iinya/Projects/Simple VJ software/simpleVJ/out/build/x64-debug/_deps/kissfft-subbuild/kissfft-populate-prefix/src/kissfft-populate-stamp"
)

set(configSubDirs )
foreach(subDir IN LISTS configSubDirs)
    file(MAKE_DIRECTORY "C:/Users/iinya/Projects/Simple VJ software/simpleVJ/out/build/x64-debug/_deps/kissfft-subbuild/kissfft-populate-prefix/src/kissfft-populate-stamp/${subDir}")
endforeach()
if(cfgdir)
  file(MAKE_DIRECTORY "C:/Users/iinya/Projects/Simple VJ software/simpleVJ/out/build/x64-debug/_deps/kissfft-subbuild/kissfft-populate-prefix/src/kissfft-populate-stamp${cfgdir}") # cfgdir has leading slash
endif()
