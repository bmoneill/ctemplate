#include "mylib.h"

#include "unity.h"

#include <string.h>

void setUp(void) {}

void tearDown(void) {}

void test_mylib_add(void) { TEST_ASSERT_EQUAL_INT(5, mylib_add(2, 3)); }

void test_mylib_version(void) {
    const char* version = mylib_version();
    TEST_ASSERT_EQUAL_STRING(MYLIB_VERSION, version);
    // "unknown" means CMake did not pass the version to the library
    TEST_ASSERT_NOT_EQUAL(0, strcmp("unknown", version));
}
