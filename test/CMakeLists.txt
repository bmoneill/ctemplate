function(add_library_test name)
  set(test_src "${CMAKE_CURRENT_SOURCE_DIR}/test_${name}.c")
  set(runner_src "${CMAKE_CURRENT_BINARY_DIR}/test_${name}_runner.c")

  add_custom_command(
        OUTPUT ${runner_src}
        COMMAND ruby ${CMAKE_SOURCE_DIR}/external/Unity/auto/generate_test_runner.rb ${test_src} ${runner_src}
        DEPENDS ${test_src} ${CMAKE_SOURCE_DIR}/external/Unity/auto/generate_test_runner.rb
        COMMENT "Generating ${runner_src}"
    )

  # A tool may already use this target name (tools/mylib_tests.c, for example)
  set(test_target ${name}_tests)
  while(TARGET ${test_target})
    set(test_target ${test_target}_test)
  endwhile()

  # Define the test executable
  add_executable(${test_target} ${test_src} ${runner_src})
  set_target_properties(${test_target} PROPERTIES OUTPUT_NAME ${name}_tests)
  target_include_directories(${test_target} PRIVATE ${CMAKE_SOURCE_DIR}/test)
  # TEST is defined for your test code only, not for the library
  target_compile_definitions(${test_target} PRIVATE TEST)

  target_link_libraries(${test_target} ${LIBRARY_NAME} Unity)

  # Register as a CTest test
  add_test(NAME ${name} COMMAND ${test_target})
endfunction()

# Add individual tests here
file(GLOB TEST_FILES CONFIGURE_DEPENDS "test_*.c")
foreach(test_file ${TEST_FILES})
  get_filename_component(test_name ${test_file} NAME_WLE)
  # Drop only the leading "test_" (5 characters)
  string(SUBSTRING ${test_name} 5 -1 test_name)
  add_library_test(${test_name})
endforeach()
