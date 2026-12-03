#include "input.h"

int read_row(FILE *file, deque *d) {
    int value;
    int c;

    while (1) {
        c = fgetc(file);

        if (c == '\n' || c == EOF) {
            break;
        }

        if (c == ' ' || c == '\t') {
            continue;
        }

        ungetc(c, file);

        if (fscanf(file, "%d", &value) != 1) {
            while ((c = fgetc(file)) != '\n' && c != EOF) {
            }

            clear(d);
            return 0;
        }

        push_back(d, value);
    }

    if (empty(d)) {
        if (c == EOF) {
            return -1;
        }

        return 0;
    }

    return 1;
}