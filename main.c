#include <stdio.h>
#include <string.h>
#include "deque.h"
#include "sort.h"
#include "input.h"
#include "test.h"

int main(int argc, char *argv[]) {
    if (argc == 2 && strcmp(argv[1], "--test") == 0) {
    FILE *file = fopen("times.csv", "w");

    if (file == NULL) {
        printf("не удалось открыть times.csv\n");
        return 1;
    }

    fprintf(file, "n,bubble,heap\n");

    for (int n = 100; n <= 700; n += 100) {
        char filename[32];

        snprintf(filename, sizeof(filename),
                 "tests/%d.txt", n);

        FILE *data = fopen(filename, "r");

        if (data == NULL) {
            printf("не удалось открыть %s\n", filename);
            fclose(file);
            return 1;
        }

        deque d;
        init(&d);

        int status = read_row(data, &d);

        fclose(data);

        if (status != 1) {
            printf("некорректные данные в %s\n", filename);
            clear(&d);
            fclose(file);
            return 1;
        }

        int n_real = count(&d);

        float b = bubble_time(&d);
        float h = heap_time(&d);

        fprintf(file, "%d,%.9f,%.9f\n", n_real, b, h);

        printf("количество элементов: %d\n", n_real);
        printf("пузырьковая: %.9f с\n", b);
        printf("пирамидальная: %.9f с\n\n", h);

        clear(&d);
    }

    if (fclose(file) != 0) {
        printf("ошибка записи в файл\n");
        return 1;
    }

    printf("результаты сохранены в times.csv\n");

    return 0;
}

    if (argc != 1) {
        if (argc != 3 || strcmp(argv[1], "--file") != 0) {
            printf("варианты запуска:\n");
            printf("./lab3\n");
            printf("./lab3 --file имя_файла\n");
            printf("./lab3 --test\n");
            return 1;
        }

        FILE *file = fopen(argv[2], "r");

        if (file == NULL) {
            printf("не удалось открыть файл\n");
            return 1;
        }

        deque original;
        deque sorted;

        init(&original);
        init(&sorted);

        if (read_row(file, &original) != 1 ||
            read_row(file, &sorted) != 1) {

            printf("некорректное содержимое файла\n");

            clear(&original);
            clear(&sorted);

            fclose(file);
            return 1;
        }

        fclose(file);

        printf("исходный ряд: ");

        while (!empty(&original)) {
            printf("%d ", pop_front(&original));
        }

        printf("\nотсортированный ряд: ");

        while (!empty(&sorted)) {
            printf("%d ", pop_front(&sorted));
        }

        printf("\n");

        return 0;
    }

    int repeat = 1;

    while (repeat == 1) {
        deque d;
        deque b;
        deque h;
        deque temp;

        init(&d);
        init(&b);
        init(&h);
        init(&temp);

        printf("введите числа через пробел: ");

        int status = read_row(stdin, &d);

        if (status == -1) {
            break;
        }

        if (status == 0) {
            printf("некорректный ввод, попробуйте снова\n");
            continue;
        }

        FILE *file = fopen("result.txt", "w");

        if (file == NULL) {
            printf("не удалось открыть файл\n");
            clear(&d);
            return 1;
        }

        copy(&d, &temp);

        printf("исходный ряд: ");

        while (!empty(&temp)) {
            int value = pop_front(&temp);

            printf("%d ", value);
            fprintf(file, "%d ", value);
        }

        fprintf(file, "\n");

        bubble(&d, &b);
        heap(&d, &h);

        printf("\nпузырьковая сортировка: ");

        while (!empty(&b)) {
            int value = pop_front(&b);

            printf("%d ", value);
            fprintf(file, "%d ", value);
        }

        fprintf(file, "\n");

        if (ferror(file)) {
            fclose(file);
            clear(&d);
            clear(&h);
            printf("\nошибка записи в файл\n");
            return 1;
        }

        if (fclose(file) != 0) {
            clear(&d);
            clear(&h);
            printf("\nошибка закрытия файла\n");
            return 1;
        }

        printf("\nпирамидальная сортировка: ");

        while (!empty(&h)) {
            printf("%d ", pop_front(&h));
        }

        printf("\nрезультат сохранён в result.txt\n");

        clear(&d);

        while (1) {
            printf("\nповторить работу? (1 - да, 0 - нет): ");

            deque answer;
            init(&answer);

            status = read_row(stdin, &answer);

            if (status == -1) {
                repeat = 0;
                break;
            }

            if (status == 1 && count(&answer) == 1) {
                repeat = pop_front(&answer);

                if (repeat == 0 || repeat == 1) {
                    break;
                }
            }

            clear(&answer);
            printf("введите 1 или 0\n");
        }
    }

    return 0;
}