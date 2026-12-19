add_library(axite SHARED)
set_target_properties(axite PROPERTIES OUTPUT_NAME "Axite")
target_compile_definitions(axite PRIVATE $<$<CONFIG:Debug>:AXITE_DBG>)

include(GenerateExportHeader)

generate_export_header(
  axite
  BASE_NAME        AXITE
  EXPORT_FILE_NAME ${CMAKE_CURRENT_BINARY_DIR}/generated/axite/export.h
)

include(GNUInstallDirs)

target_include_directories(
  axite PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include/2.2091>
  $<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}/generated>
  $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

file(GLOB_RECURSE AXITE_SOURCES CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp)
target_sources(axite PRIVATE ${AXITE_SOURCES})

install(
  TARGETS             axite
  EXPORT              axite_targets
  RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
  LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
  ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

install(
  DIRECTORY   ${CMAKE_CURRENT_SOURCE_DIR}/include/
  DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

install(
  FILES       ${CMAKE_CURRENT_BINARY_DIR}/generated/axite/export.h
  DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

set(AXITE_INSTALL_DIR ${CMAKE_INSTALL_LIBDIR}/cmake/axite)

include(CMakePackageConfigHelpers)

configure_package_config_file(
  ${CMAKE_SOURCE_DIR}/cmake/axite_config.cmake.in
  ${CMAKE_CURRENT_BINARY_DIR}/axite_config.cmake
  INSTALL_DESTINATION ${AXITE_INSTALL_DIR}
)

write_basic_package_version_file(
  ${CMAKE_CURRENT_BINARY_DIR}/axite_config_version.cmake
  VERSION       ${PROJECT_VERSION}
  COMPATIBILITY SameMajorVersion
)

install(
  EXPORT      axite_targets
  FILE        axite_targets.cmake
  NAMESPACE   axite::
  DESTINATION ${AXITE_INSTALL_DIR}
)

install(
  FILES
  ${CMAKE_CURRENT_BINARY_DIR}/axite_config.cmake
  ${CMAKE_CURRENT_BINARY_DIR}/axite_config_version.cmake
  DESTINATION ${AXITE_INSTALL_DIR}
)

set(AXITE_TMP_DIR ${CMAKE_BINARY_DIR}/.tmp)
set(FRIDA_GUM_DIR ${CMAKE_CURRENT_SOURCE_DIR}/vendor/frida-gum)

if(NOT IS_DIRECTORY ${FRIDA_GUM_DIR})
  set(FRIDA_GUM_DEVKIT_FILENAME frida-gum-devkit-17.25.2-windows-x86_64.tar.xz)
  set(FRIDA_GUM_DEVKIT_URL https://github.com/frida/frida/releases/download/17.25.2/${FRIDA_GUM_DEVKIT_FILENAME})
  set(FRIDA_GUM_DEVKIT_TMP ${AXITE_TMP_DIR}/${FRIDA_GUM_DEVKIT_FILENAME})

  file(
    DOWNLOAD
    ${FRIDA_GUM_DEVKIT_URL}
    ${FRIDA_GUM_DEVKIT_TMP}
    SHOW_PROGRESS 
    STATUS FRIDA_GUM_DOWNLOAD_STATUS
  )

  list(GET FRIDA_GUM_DOWNLOAD_STATUS 0 FRIDA_GUM_DOWNLOAD_CODE)

  if(NOT FRIDA_GUM_DOWNLOAD_CODE EQUAL 0)
    list(GET FRIDA_GUM_DOWNLOAD_STATUS 1 FRIDA_GUM_DOWNLOAD_ERROR)
    message(FATAL_ERROR ${FRIDA_GUM_DOWNLOAD_ERROR})
  endif()

  file(
    ARCHIVE_EXTRACT
    INPUT       ${FRIDA_GUM_DEVKIT_TMP}
    DESTINATION ${FRIDA_GUM_DIR}
  )
endif()

file(REMOVE_RECURSE ${AXITE_TMP_DIR})

add_library(frida_gum STATIC IMPORTED)

set_target_properties(
  frida_gum                     PROPERTIES
  IMPORTED_LOCATION             ${FRIDA_GUM_DIR}/frida-gum.lib
  INTERFACE_INCLUDE_DIRECTORIES ${FRIDA_GUM_DIR}
)

target_link_libraries(
  frida_gum INTERFACE
  ws2_32
  psapi
  shlwapi
  dnsapi
  iphlpapi
)

target_link_libraries(axite PRIVATE frida_gum)

if (DEFINED AXITE_RUNTIME_OUTPUT_DIRECTORY)
  add_custom_command(
    TARGET axite POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different $<TARGET_FILE:axite> ${AXITE_RUNTIME_OUTPUT_DIRECTORY}
    VERBATIM
  )
endif()