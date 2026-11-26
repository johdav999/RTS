cmake_minimum_required(VERSION 3.22)
project(ThawLine VERSION 0.1.0 LANGUAGES C CXX)

if(NOT WIN32 OR NOT MSVC OR NOT CMAKE_SIZEOF_VOID_P EQUAL 8)
  message(FATAL_ERROR "Thaw Line requires Windows x64 and the MSVC toolchain.")
endif()

set(WEBENGINE_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/../WebEngine" CACHE PATH "WebEngine source checkout")
if(NOT EXISTS "${WEBENGINE_ROOT}/include/engine/desktop.hpp")
  message(FATAL_ERROR "Set WEBENGINE_ROOT to the WebEngine checkout described in README.md.")
endif()

set(WEBENGINE_BUILD_WINDOWS ON)
set(WEBENGINE_WINDOWS_D3D12 ON)
set(WEBENGINE_WINDOWS_DAWN OFF)

# Make the imported SDL target visible here for runtime staging as well as in WebEngine.
find_package(SDL3 3.4.18 CONFIG REQUIRED HINTS "${WEBENGINE_ROOT}/build/dependencies/windows/sdl/SDL3-3.4.18")
add_subdirectory("${WEBENGINE_ROOT}" "${CMAKE_CURRENT_BINARY_DIR}/webengine" EXCLUDE_FROM_ALL)

add_executable(thaw_line src/main.cpp src/fjord.cpp src/logistics.cpp)
target_compile_features(thaw_line PRIVATE cxx_std_20)
target_compile_options(thaw_line PRIVATE /W4 /utf-8)
target_link_libraries(thaw_line PRIVATE WebEngine::Desktop)

add_custom_command(TARGET thaw_line POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E copy_if_different
    "$<TARGET_FILE:SDL3::SDL3-shared>" "$<TARGET_FILE_DIR:thaw_line>"
  COMMAND ${CMAKE_COMMAND} -E make_directory "$<TARGET_FILE_DIR:thaw_line>/assets/fonts"
  COMMAND ${CMAKE_COMMAND} -E copy_if_different
    "${WEBENGINE_ROOT}/third_party/noto/NotoSans-Regular.ttf"
    "$<TARGET_FILE_DIR:thaw_line>/assets/fonts/NotoSans-Regular.ttf"
  COMMAND ${CMAKE_COMMAND} -E copy_if_different
    "${WEBENGINE_ROOT}/third_party/noto/LICENSE"
    "$<TARGET_FILE_DIR:thaw_line>/assets/fonts/LICENSE"
  VERBATIM)
