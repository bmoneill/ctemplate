include(GNUInstallDirs)

# Let installed tools find your installed library, even if you move the install
# directory. If you set CMAKE_INSTALL_RPATH yourself, your value is used instead
if(NOT DEFINED CMAKE_INSTALL_RPATH)
  file(RELATIVE_PATH BIN_TO_LIB "${CMAKE_INSTALL_FULL_BINDIR}" "${CMAKE_INSTALL_FULL_LIBDIR}")
  if(APPLE)
    set(CMAKE_INSTALL_RPATH "@loader_path/${BIN_TO_LIB}")
  else()
    set(CMAKE_INSTALL_RPATH "$ORIGIN/${BIN_TO_LIB}")
  endif()
endif()

# Find all .c files and create executables
file(GLOB TOOL_SOURCES CONFIGURE_DEPENDS "*.c")
foreach(tool_src ${TOOL_SOURCES})
  # Extract executable name from filename (tool.c -> tool)
  get_filename_component(tool_name ${tool_src} NAME_WLE)

  # A tool can share your library's name, but two CMake targets cannot
  set(tool_target ${tool_name})
  if(TARGET ${tool_target})
    set(tool_target ${tool_name}_tool)
  endif()

  add_executable(${tool_target} ${tool_src})
  set_target_properties(${tool_target} PROPERTIES OUTPUT_NAME ${tool_name})
  target_link_libraries(${tool_target} PRIVATE ${LIBRARY_NAME})
  install(TARGETS ${tool_target} RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
endforeach()
