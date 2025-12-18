#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>

int main() {
    FILE *file = fopen("input.txt", "r");
    if (!file) {
        perror("Ошибка открытия файла");
        return 1;
    }

    char line[1024];
    int line_num = 1;

    while (fgets(line, sizeof(line), file)) {
        int count = 0;
        int i = 0;
        int len = strlen(line);

        while (i < len - 1) {
            // Пропускаем нецифры
            while (i < len && !isdigit((unsigned char)line[i])) i++;
            if (i >= len - 1) break;

            // Проверяем: слева нецифра ИЛИ начало строки
            int left_ok = (i == 0 || !isalnum((unsigned char)line[i-1]));

            // Собираем цифры
            unsigned long num = 0;
            int start = i;
            while (i < len && isdigit((unsigned char)line[i])) {
                int digit = line[i] - '0';
                if (num <= (65535UL - digit) / 10) {
                    num = num * 10 + digit;
                } else {
                    num = 65536;  // Маркер переполнения
                    break;
                }
                i++;
            }

            // Проверяем: справа нецифра ИЛИ конец строки
            int right_ok = (i == len || !isalnum((unsigned char)line[i]));

            // Считаем только если число положительное, в диапазоне И изолировано
            if (left_ok && right_ok && num > 0 && num <= 65535UL && i > start) {
                count++;
            }
        }

        printf("In stroka %d: %d positive numbers\n", line_num++, count);
    }

    fclose(file);
    return 0;
}
