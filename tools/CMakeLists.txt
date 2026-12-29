# Find all .c files and create executables
file(GLOB TOOL_SOURCES CONFIGURE_DEPENDS "*.c")
foreach(tool_src ${TOOL_SOURCES})
  # Extract executable name from filename (tool.c -> tool)
  get_filename_component(tool_name ${tool_src} NAME_WE)

  # A tool can share your library's name, but two CMake targets cannot
  set(tool_target ${tool_name})
  if(TARGET ${tool_target})
    set(tool_target ${tool_name}_tool)
  endif()

  add_executable(${tool_target} ${tool_src})
  set_target_properties(${tool_target} PROPERTIES OUTPUT_NAME ${tool_name})
  target_link_libraries(${tool_target} PRIVATE ${LIBRARY_NAME})
  install(TARGETS ${tool_target} RUNTIME DESTINATION bin)
endforeach()
