/**
 * @file mylib.h
 * @brief Header file for the mylib library.
 * This file declares the functions provided by the mylib library.
 */
#ifndef MYLIB_H
#define MYLIB_H

#ifndef MYLIB_VERSION
#define MYLIB_VERSION "unknown"
#endif

int         mylib_add(int, int);
const char* mylib_version(void);

#endif
