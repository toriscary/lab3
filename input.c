#include <limits.h>
#include <stdlib.h>
#include "input.h"

int read_row(FILE *file, deque *d) {
    int c = fgetc(file);

    while (c != '\n' && c != EOF) {
        if (c == ' ') {
            c = fgetc(file);
            continue;
        }

        int sign = 1;
        int value = 0;
        int limit = -INT_MAX;

        if (c == '-') {
            sign = -1;
            limit = INT_MIN;
            c = fgetc(file);
        } 
        else if (c == '+') {
            c = fgetc(file);
        }

        if (c < '0' || c > '9') {
            while (c != '\n' && c != EOF) {
                c = fgetc(file);
            }

            clear(d);
            return 0;
        }

        while (c >= '0' && c <= '9') {
            char str[2];

            str[0] = c;
            str[1] = '\0';

            int digit = atoi(str);

            if (value < (limit + digit) / 10) {
                break;
            }

            value = value * 10 - digit;
            c = fgetc(file);
        }

        if (c != ' ' && c != '\n' && c != EOF) {
            break;
        }

        if (sign == 1) {
            value = -value;
        }

        push_back(d, value);
    }

    if (c != '\n' && c != EOF) {
        while (c != '\n' && c != EOF) {
            c = fgetc(file);
        }

        clear(d);
        return 0;
    }

    if (ferror(file)) {
        clear(d);
        return -1;
    }

    if (empty(d)) {
        if (c == EOF) {
            return -1;
        }

        return 0;
    }

    return 1;
}