# Get git commit hash
execute_process(
    COMMAND git rev-parse --short HEAD
    WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
    OUTPUT_VARIABLE GIT_COMMIT_HASH
    OUTPUT_STRIP_TRAILING_WHITESPACE
)

# Find all .c files and create executables
file(GLOB TOOL_SOURCES "*.c")
foreach(tool_src ${TOOL_SOURCES})
  # Extract executable name from filename (tool.c -> tool)
  get_filename_component(tool_name ${tool_src} NAME_WE)

  add_executable(${tool_name} ${tool_src})
  target_link_libraries(${tool_name} PRIVATE mylib)
  install(TARGETS ${tool_name} RUNTIME DESTINATION bin)
endforeach()
