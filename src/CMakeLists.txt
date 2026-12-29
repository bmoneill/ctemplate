# The library name and version are set in the top-level CMakeLists.txt

include(GNUInstallDirs)

set(LIBRARY_BASE_PATH ".")

INCLUDE_DIRECTORIES (
 "${LIBRARY_BASE_PATH}"
)

file(GLOB LIBRARY_PUBLIC_SRC CONFIGURE_DEPENDS "*.c")
file(GLOB LIBRARY_PUBLIC_HEADERS CONFIGURE_DEPENDS "*.h")

# A library needs a source file, so build a placeholder until you add one
if(NOT LIBRARY_PUBLIC_SRC)
  set(LIBRARY_PUBLIC_SRC "${CMAKE_CURRENT_BINARY_DIR}/placeholder.c")
  file(WRITE "${LIBRARY_PUBLIC_SRC}" "const int library_placeholder = 0;\n")
endif()

add_library (
 ${LIBRARY_NAME} SHARED ${LIBRARY_PUBLIC_SRC}
)

add_library (
 ${LIBRARY_NAME}_static STATIC ${LIBRARY_PUBLIC_SRC}
)

set_target_properties(
 ${LIBRARY_NAME} PROPERTIES
 VERSION		${PROJECT_VERSION}
 SOVERSION	${PROJECT_VERSION_MAJOR}
 PUBLIC_HEADER  "${LIBRARY_PUBLIC_HEADERS}"
)

set_target_properties(
 ${LIBRARY_NAME}_static PROPERTIES
 OUTPUT_NAME    ${LIBRARY_NAME}
 PUBLIC_HEADER  "${LIBRARY_PUBLIC_HEADERS}"
)

# Compiler definitions
if(TEST)
  set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -DTEST")
endif()

# Library installation directives
INSTALL (
 TARGETS ${LIBRARY_NAME} ${LIBRARY_NAME}_static
 LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
 ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
 PUBLIC_HEADER DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)
