# Find all .c files and create executables
file(GLOB TOOL_SOURCES CONFIGURE_DEPENDS "*.c")
foreach(tool_src ${TOOL_SOURCES})
  # Extract executable name from filename (tool.c -> tool)
  get_filename_component(tool_name ${tool_src} NAME_WE)

  add_executable(${tool_name} ${tool_src})
  target_link_libraries(${tool_name} PRIVATE ${LIBRARY_NAME})
  install(TARGETS ${tool_name} RUNTIME DESTINATION bin)
endforeach()
