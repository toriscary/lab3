#include <limits.h>
#include "input.h"

int read_row(FILE *file, deque *d) {
    int c = fgetc(file);

    while (c != '\n' && c != EOF) {
        if (c == ' ' || c == '\t') {
            c = fgetc(file);
            continue;
        }

        int sign = 1;
        int value = 0;

        if (c == '-') {
            sign = -1;
            c = fgetc(file);
        } else if (c == '+') {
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
            int digit = c - '0';

            if (value < (INT_MIN + digit) / 10 ||
                (sign == 1 &&
                 value < (-INT_MAX + digit) / 10)) {
                break;
            }

            value = value * 10 - digit;
            c = fgetc(file);
        }

        if (c != ' ' && c != '\t' &&
            c != '\n' && c != EOF) {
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