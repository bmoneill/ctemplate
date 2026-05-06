#include "mylib.h"

#include <stdio.h>

int main(void) {
    printf("Enter two numbers: ");
    int a, b;
    if (scanf("%d %d", &a, &b) != 2) {
        fprintf(stderr, "Invalid input. Please enter two integers.\n");
    } else {
        int result = mylib_add(a, b);
        printf("The sum of %d and %d is: %d\n", a, b, result);
    }

    return 0;
}
