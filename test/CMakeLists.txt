function(add_library_test name)
  set(test_src "${CMAKE_CURRENT_SOURCE_DIR}/test_${name}.c")
  set(runner_src "${CMAKE_CURRENT_BINARY_DIR}/test_${name}_runner.c")

  add_custom_command(
        OUTPUT ${runner_src}
        COMMAND ruby ${CMAKE_SOURCE_DIR}/external/Unity/auto/generate_test_runner.rb ${test_src} ${runner_src}
        DEPENDS ${test_src} ${CMAKE_SOURCE_DIR}/external/Unity/auto/generate_test_runner.rb
        COMMENT "Generating ${runner_src}"
    )

  # Define the test executable
  add_executable(${name}_tests ${test_src} ${runner_src})
  target_include_directories(${name}_tests PRIVATE ${CMAKE_SOURCE_DIR}/test)
  # TEST is defined for your test code only, not for the library
  target_compile_definitions(${name}_tests PRIVATE TEST)

  target_link_libraries(${name}_tests ${LIBRARY_NAME} Unity)

  # Register as a CTest test
  add_test(NAME ${name} COMMAND ${name}_tests)
endfunction()

# Add individual tests here
file(GLOB TEST_FILES CONFIGURE_DEPENDS "test_*.c")
foreach(test_file ${TEST_FILES})
  get_filename_component(test_name ${test_file} NAME_WLE)
  # Drop only the leading "test_" (5 characters)
  string(SUBSTRING ${test_name} 5 -1 test_name)
  add_library_test(${test_name})
endforeach()
