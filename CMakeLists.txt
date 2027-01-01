cmake_minimum_required(VERSION 3.16)
project(blackhole LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Optimised build (-O3) unless another type is asked for; a debug ray tracer is painfully slow
if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

# Write build/compile_commands.json so clangd knows the include paths
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Only build stage folders whose main.cpp is non-empty (empty = not started yet)
function(has_main dir out)
  set(${out} FALSE PARENT_SCOPE)
  if(IS_DIRECTORY "${dir}" AND EXISTS "${dir}/main.cpp")
    file(SIZE "${dir}/main.cpp" sz)
    if(sz GREATER 0)
      set(${out} TRUE PARENT_SCOPE)
    endif()
  endif()
endfunction()

# One executable per stage: stages/01_rays -> blackhole_01_rays
find_package(raylib QUIET)
find_package(Eigen3 QUIET NO_MODULE)
find_package(OpenMP QUIET) # lets a stage use all CPU cores
if(raylib_FOUND AND TARGET Eigen3::Eigen)
  file(GLOB STAGE_DIRS LIST_DIRECTORIES true "${CMAKE_SOURCE_DIR}/stages/*")
  foreach(dir ${STAGE_DIRS})
    has_main("${dir}" ok)
    if(ok)
      get_filename_component(name "${dir}" NAME)
      add_executable(blackhole_${name} "${dir}/main.cpp")
      target_link_libraries(blackhole_${name} PRIVATE raylib Eigen3::Eigen)
      target_compile_options(blackhole_${name} PRIVATE -Wall -Wextra)
      if(OpenMP_CXX_FOUND)
        target_link_libraries(blackhole_${name} PRIVATE OpenMP::OpenMP_CXX)
      endif()
    endif()
  endforeach()
else()
  message(WARNING "raylib or Eigen3 not found - skipping stage targets (sudo pacman -S raylib eigen)")
endif()
