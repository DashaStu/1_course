#include <stdio.h>
#include <string.h>

#define MAX_DIGITS 17

int main(void) {
    char s[256];

    while (scanf("%255s", s) == 1 && strcmp(s, "0") != 0 && strcmp(s, "-0") != 0) {

        int len = strlen(s);
        int start = 0;
        int sign = 1;

        if (s[0] == '-') {
            sign = -1;
            start = 1;
            len--;
        }

        if (len > MAX_DIGITS) {
            printf("result: too big\n");
            continue;
        }


        char out[256];
        int out_len = 0;
        // идём справа налево по цифрам
        for (int i = (int)strlen(s) - 1, pos = 0; i >= start; --i, ++pos) {
            if (pos % 2 == 1) {
                out[out_len++] = s[i];
            }
        }
        if (out_len == 0) {
            printf("result: 0\n");
            continue;
        }

        printf("result: ");
        if (sign < 0) putchar('-');
        for (int i = out_len - 1; i >= 0; --i) {
            putchar(out[i]);
        }
        putchar('\n');
    }
    return 0;
}
