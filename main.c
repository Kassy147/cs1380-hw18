/*
 * Demonstrates growing a weather station log with realloc.
 * Student: Kassy
 */

#include <stdio.h>
#include "station.h"

int main(void) {
    int n = 3;
    int *log = make_log(n);

    if (log == NULL) {
        printf("Could not allocate log.\n");
        return 1;
    }

    log[0] = 68;
    log[1] = 71;
    log[2] = 64;

    printf("Start n=%d: ", n);
    print_log(log, n);

    int *temp = grow_log(log, n, 6);

    if (temp == NULL) {
        printf("Could not grow log.\n");
        free_log(&log);
        return 1;
    }

    log = temp;
    log[3] = 74;
    log[4] = 72;
    log[5] = 70;
    n = 6;

    printf("After grow n=%d: ", n);
    print_log(log, n);

    temp = append_reading(log, &n, 67);

    if (temp == NULL) {
        printf("Could not append reading.\n");
        free_log(&log);
        return 1;
    }

    log = temp;

    temp = append_reading(log, &n, 69);

    if (temp == NULL) {
        printf("Could not append reading.\n");
        free_log(&log);
        return 1;
    }

    log = temp;

    printf("After append n=%d: ", n);
    print_log(log, n);

    printf("max = %d\n", max_reading(log, n));

    printf("\nNULL checks:\n");
    print_log(NULL, 3);
    printf("max of NULL = %d\n", max_reading(NULL, 3));

    free_log(&log);

    printf("After free_log, pointer is %s\n",
           log == NULL ? "NULL" : "not NULL");

    return 0;
}