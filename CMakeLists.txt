cmake_minimum_required(VERSION 3.16)
project(rocket LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Write build/compile_commands.json so clangd knows the include paths
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Web build (emcmake, see scripts/build_web.sh): the stages/ sims as .html/.js/.wasm.
# raylib is fetched and built for PLATFORM_WEB; Eigen is header-only, so it is just an include path.
# return() at the end leaves the native build below untouched.
if(EMSCRIPTEN)
  include(FetchContent)
  set(PLATFORM Web CACHE STRING "" FORCE)
  set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
  FetchContent_Declare(raylib
    GIT_REPOSITORY https://github.com/raysan5/raylib.git
    GIT_TAG 6.2
    GIT_SHALLOW TRUE)
  FetchContent_MakeAvailable(raylib)

  set(EIGEN3_INCLUDE_DIR "/usr/include/eigen3" CACHE PATH "Eigen headers (the folder holding Eigen/)")

  set(CMAKE_EXECUTABLE_SUFFIX ".html")
  file(GLOB STAGE_DIRS LIST_DIRECTORIES true "${CMAKE_SOURCE_DIR}/stages/*")
  foreach(dir ${STAGE_DIRS})
    if(IS_DIRECTORY "${dir}" AND EXISTS "${dir}/main.cpp")
      file(SIZE "${dir}/main.cpp" sz)
      if(sz GREATER 0)
        get_filename_component(name "${dir}" NAME)
        add_executable(${name} "${dir}/main.cpp")
        target_include_directories(${name} PRIVATE "${EIGEN3_INCLUDE_DIR}")
        target_link_libraries(${name} PRIVATE raylib)
        # ASYNCIFY lets the plain while (!WindowShouldClose()) loops yield to the browser
        target_link_options(${name} PRIVATE
          -sUSE_GLFW=3 -sASYNCIFY -sALLOW_MEMORY_GROWTH=1
          "--shell-file=${CMAKE_SOURCE_DIR}/scripts/web_shell.html")
        set_target_properties(${name} PROPERTIES LINK_DEPENDS "${CMAKE_SOURCE_DIR}/scripts/web_shell.html")
      endif()
    endif()
  endforeach()
  return()
endif()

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

# One executable per stage: stages/01_fly -> rocket_01_fly
find_package(raylib QUIET)
find_package(Eigen3 QUIET NO_MODULE)
if(raylib_FOUND AND TARGET Eigen3::Eigen)
  file(GLOB STAGE_DIRS LIST_DIRECTORIES true "${CMAKE_SOURCE_DIR}/stages/*")
  foreach(dir ${STAGE_DIRS})
    has_main("${dir}" ok)
    if(ok)
      get_filename_component(name "${dir}" NAME)
      add_executable(rocket_${name} "${dir}/main.cpp")
      target_link_libraries(rocket_${name} PRIVATE raylib Eigen3::Eigen)
    endif()
  endforeach()
else()
  message(WARNING "raylib or Eigen3 not found - skipping stage targets (sudo pacman -S raylib eigen)")
endif()
