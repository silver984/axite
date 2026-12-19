add_executable(axite_scanner)

set_target_properties(
  axite_scanner PROPERTIES
  OUTPUT_NAME      "AxiteScanner"
  WIN32_EXECUTABLE TRUE
)

if(MSVC)
  target_link_options(axite_scanner PRIVATE /SUBSYSTEM:WINDOWS /ENTRY:mainCRTStartup)
elseif(CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  if(CMAKE_LINKER MATCHES "lld-link|link.exe")
    target_link_options(axite_scanner PRIVATE -Wl,/subsystem:windows -Wl,/entry:mainCRTStartup)
  else()
    target_link_options(axite_scanner PRIVATE -mwindows)
  endif()
elseif(CMAKE_CXX_COMPILER_ID MATCHES "GNU")
  target_link_options(axite_scanner PRIVATE -mwindows)
endif()

file(GLOB_RECURSE AXITE_SCANNER_SOURCES CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp)
target_sources(axite_scanner PRIVATE ${AXITE_SCANNER_SOURCES})

include(${CMAKE_SOURCE_DIR}/cmake/CPM.cmake)

set(SDL_SHARED OFF CACHE BOOL "" FORCE)
set(SDL_STATIC ON CACHE BOOL "" FORCE)
set(SDL_TEST_LIBRARY OFF CACHE BOOL "" FORCE)

CPMAddPackage(
  NAME              SDL3
  GITHUB_REPOSITORY libsdl-org/SDL
  GIT_TAG           release-3.4.20
  GIT_SHALLOW       TRUE
)

set(GLAD_DIR ${CMAKE_CURRENT_SOURCE_DIR}/vendor/glad)
add_library(glad STATIC ${GLAD_DIR}/src/glad.c)
target_include_directories(glad PUBLIC ${GLAD_DIR}/include)

CPMAddPackage(
  NAME              imgui
  GITHUB_REPOSITORY ocornut/imgui
  GIT_TAG           v1.92.9-docking
  GIT_SHALLOW       TRUE
  DOWNLOAD_ONLY     TRUE
)

add_library(
  imgui STATIC
  ${imgui_SOURCE_DIR}/imgui.cpp
  ${imgui_SOURCE_DIR}/imgui_draw.cpp
  ${imgui_SOURCE_DIR}/imgui_tables.cpp
  ${imgui_SOURCE_DIR}/imgui_widgets.cpp
  ${imgui_SOURCE_DIR}/backends/imgui_impl_sdl3.cpp
  ${imgui_SOURCE_DIR}/backends/imgui_impl_opengl3.cpp
)

target_include_directories(
  imgui PUBLIC
  ${imgui_SOURCE_DIR}
  ${imgui_SOURCE_DIR}/backends
)

target_link_libraries(imgui PUBLIC SDL3::SDL3)

target_link_libraries(
  axite_scanner PRIVATE
  SDL3::SDL3
  glad
  imgui
)

if (DEFINED AXITE_RUNTIME_OUTPUT_DIRECTORY)
  add_custom_command(
    TARGET axite_scanner POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different $<TARGET_FILE:axite_scanner> ${AXITE_RUNTIME_OUTPUT_DIRECTORY}
    VERBATIM
  )
endif()