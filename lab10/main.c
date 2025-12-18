#include <stdio.h>
#include <stdlib.h>

int main(void) {
    FILE *in = fopen("input.txt", "r");
    if (!in) {
        perror("input");
        return 1;
    }

    FILE *out = fopen("output.txt", "w");
    if (!out) {
        perror("output");
        fclose(in);
        return 1;
    }

    int n;
    int matrixIndex = 1;

    // Читаем матрицы, пока удаётся прочитать n
    while (fscanf(in, "%d", &n) == 1) {
        if (n <= 0) {
            // Некорректный размер – можно пропустить или выйти
            break;
        }

        // Выделяем память под матрицу n x n
        int **a = malloc(n * sizeof(int *));
        if (!a) {
            perror("malloc rows");
            break;
        }
        for (int i = 0; i < n; ++i) {
            a[i] = malloc(n * sizeof(int));
            if (!a[i]) {
                perror("malloc row");
                // освобождаем уже выделенные строки
                for (int k = 0; k < i; ++k) free(a[k]);
                free(a);
                fclose(in);
                fclose(out);
                return 1;
            }
        }

        // Читаем элементы матрицы
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
                if (fscanf(in, "%d", &a[i][j]) != 1) {
                    // В файле закончились данные – корректно выходим
                    // освобождаем память
                    for (int k = 0; k < n; ++k) free(a[k]);
                    free(a);
                    fclose(in);
                    fclose(out);
                    return 0;
                }
            }
        }

        // Находим минимальный элемент
        int mn = a[0][0];
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
                if (a[i][j] < mn) mn = a[i][j];
            }
        }

        // Помечаем строки, содержащие минимум
        int *badRow = calloc(n, sizeof(int));
        if (!badRow) {
            perror("calloc");
            for (int k = 0; k < n; ++k) free(a[k]);
            free(a);
            fclose(in);
            fclose(out);
            return 1;
        }

        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
                if (a[i][j] == mn) {
                    badRow[i] = 1;
                    break;
                }
            }
        }

        // Выводим матрицу с удалёнными строками
        // (можно пометить, какая это матрица)
        fprintf(out, "Matrix %d (min = %d):\n", matrixIndex++, mn);

        int remainingRows = 0;
        for (int i = 0; i < n; ++i)
            if (!badRow[i]) remainingRows++;

        if (remainingRows == 0) {
            fprintf(out, "All rows removed\n\n");
        } else {
            for (int i = 0; i < n; ++i) {
                if (badRow[i]) continue;
                for (int j = 0; j < n; ++j) {
                    fprintf(out, "%d ", a[i][j]);
                }
                fprintf(out, "\n");
            }
            fprintf(out, "\n");
        }

        // Освобождаем память
        free(badRow);
        for (int i = 0; i < n; ++i) free(a[i]);
        free(a);
    }

    fclose(in);
    fclose(out);
    return 0;
}
