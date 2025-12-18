#include <stdio.h>
#include <string.h>
#include <ctype.h>

int is_vowel(char c) {
    c = tolower((unsigned char)c);
    return strchr("aeiouy", c) != NULL;
}

int is_sonorous(char c) {
    c = tolower((unsigned char)c);
    // здесь выбери свой набор "звонких" в латинице для моделирования
    return strchr("bvgdzlmnrj", c) != NULL;
}

int main() {
    FILE *f = fopen("input.txt", "r");
    if (!f) {
        perror("file");
        return 1;
    }

    char line[1024];
    int line_num = 1;

    while (fgets(line, sizeof(line), f)) {
        int found = 0;
        int i = 0, len = strlen(line);

        while (i < len && !found) {
            while (i < len && !isalpha((unsigned char)line[i]))
                i++;
            if (i >= len) break;

            int start = i;
            while (i < len && isalpha((unsigned char)line[i]))
                i++;

            int ok = 1;
            for (int j = start; j < i && ok; j++) {
                char c = line[j];
                if (is_vowel(c))
                    continue;
                if (!is_sonorous(c))
                    ok = 0;
            }

            if (ok && i > start)
                found = 1;
        }

        printf("Строка %d: %s\n", line_num++, found ? "YES" : "NO");
    }

    fclose(f);
    return 0;
}
