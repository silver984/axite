cmake_minimum_required(VERSION 3.31...4.4)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_SCAN_FOR_MODULES OFF)

project(axite VERSION 1.0.0 LANGUAGES C CXX)

if(NOT WIN32)
  message(FATAL_ERROR "[Axite] This platform is currently not supported by this SDK.")
endif()

if(NOT CMAKE_SIZEOF_VOID_P EQUAL 8)
  message(FATAL_ERROR "[Axite] This SDK is strictly 64-bit only.")
endif()

if(DEFINED ENV{AXITE_GEOMETRY_DASH_DIR})
  message(STATUS "[Axite] Found Geometry Dash's directory. Path: \"$ENV{AXITE_GEOMETRY_DASH_DIR}\"")
  set(AXITE_RUNTIME_OUTPUT_DIRECTORY $ENV{AXITE_GEOMETRY_DASH_DIR})
else()
  message(STATUS "[Axite] Couldn't find Geometry Dash's directory. Runtime output will be stored in \"${CMAKE_BINARY_DIR}/axite/bin\" instead.")
  set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/axite/bin)
endif()

add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/scanner)
add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/sdk)
add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/zlib1)