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

# Target names that CMake and the tests already use
set(TAKEN_NAMES
    all ALL_BUILD clean edit_cache help install INSTALL preinstall rebuild_cache
    RUN_TESTS test Unity ZERO_CHECK)

# Find all .c files and create executables
file(GLOB TOOL_SOURCES CONFIGURE_DEPENDS "*.c")
foreach(tool_src ${TOOL_SOURCES})
  # Extract executable name from filename (tool.c -> tool)
  get_filename_component(tool_name ${tool_src} NAME_WLE)

  # A tool can have a name that is taken, such as "test" or your library's name.
  # Its CMake target gets "_tool" added, and the program keeps the file's name
  set(tool_target ${tool_name})
  while(TARGET ${tool_target} OR tool_target IN_LIST TAKEN_NAMES)
    set(tool_target ${tool_target}_tool)
  endwhile()

  add_executable(${tool_target} ${tool_src})
  set_target_properties(${tool_target} PROPERTIES OUTPUT_NAME ${tool_name})
  target_link_libraries(${tool_target} PRIVATE ${LIBRARY_NAME})
  install(TARGETS ${tool_target} RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
endforeach()
