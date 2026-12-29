#include "mylib.h"

#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/**
 * @brief Reads one whitespace-separated integer from standard input.
 * scanf("%d") is not used because its behavior is undefined if the number does not fit in an int.
 * @param out Where to store the integer.
 * @return 1 on success, or 0 if the input is missing, is not an integer, or is out of range.
 */
static int read_int(int* out) {
    char word[32];
    if (scanf("%31s", word) != 1 || strlen(word) == sizeof(word) - 1) {
        return 0; // No input, or too long to have been read in full
    }

    char* end;
    errno      = 0;
    long value = strtol(word, &end, 10);
    if (*end != '\0' || errno == ERANGE || value < INT_MIN || value > INT_MAX) {
        return 0;
    }

    *out = (int) value;
    return 1;
}

int main(void) {
    printf("Enter two numbers: ");
    int a, b;
    if (!read_int(&a) || !read_int(&b)) {
        fprintf(stderr,
                "Invalid input. Please enter two integers from %d to %d.\n",
                INT_MIN,
                INT_MAX);
        return EXIT_FAILURE;
    }

    // Check before adding: signed integer overflow is undefined behavior
    if ((b > 0 && a > INT_MAX - b) || (b < 0 && a < INT_MIN - b)) {
        fprintf(stderr, "The sum of %d and %d does not fit in an int.\n", a, b);
        return EXIT_FAILURE;
    }

    int result = mylib_add(a, b);
    printf("The sum of %d and %d is: %d\n", a, b, result);

    return EXIT_SUCCESS;
}
