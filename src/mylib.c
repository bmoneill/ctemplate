/**
 * @file mylib.c
 * @brief Implementation of the mylib library functions.
 * This file provides the definitions for the functions declared in mylib.h.
 */
#include "mylib.h"

#include <stdio.h>

/**
 * @brief Adds two integers together.
 * @param a The first integer.
 * @param b The second integer.
 * @return The sum of a and b.
 * @warning The sum must fit in an int, as signed integer overflow is undefined behavior.
 * The caller is responsible for checking this.
 */
int mylib_add(int a, int b) { return a + b; }

/**
 * @brief Retrieves the version of the mylib library.
 * @return A string representing the version of the library.
 */
const char* mylib_version(void) { return MYLIB_VERSION; }
