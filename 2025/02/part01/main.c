/*
- Invalid Product Ids
- ranges sperated by , first id and last id seperated by -
- any id made only of digits repeated twice eg 55 - 5 twice
- leading zeros are invalid 0101
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int is_repeated_twice(const char *s) {
    size_t len = strlen(s);
    if (len % 2 != 0) return 0;

    size_t half = len / 2;
    for (size_t i = 0; i < half; i++) {
        if (s[i] != s[i + half]) {
            return 0;
        }
    }
    return 1;
}

int main(void) {
    FILE *fileptr = fopen("input.txt", "r");
    if (fileptr == NULL) {
        printf("Error: Could not open input.txt\n");
        return 1;
    }

    // 11-22,95-115,998-1012,...
    char buffer[2048];
    long long total_sum = 0;

    while (fgets(buffer, sizeof(buffer), fileptr) != NULL) {
        buffer[strcspn(buffer, "\r\n")] = '\0';

        //11-22
        //95-115
        //998-1012
        char *range;
        char *saveptr1;

        for (range = strtok_r(buffer, ",", &saveptr1);
             range != NULL;
             range = strtok_r(NULL, ",", &saveptr1)) {

            if (*range == '\0') continue;

            // 11
            // 22
            // 95
            // 115
            char *start_str;
            char *end_str;
            char *saveptr2;

            start_str = strtok_r(range, "-", &saveptr2);
            end_str   = strtok_r(NULL, "-", &saveptr2);

            if (start_str == NULL || end_str == NULL) {
                continue;
            }

            long long start = strtoll(start_str, NULL, 10);
            long long end   = strtoll(end_str, NULL, 10);

            for (long long n = start; n <= end; n++) {
                char id_str[32];
                sprintf(id_str, "%lld", n);

                if (is_repeated_twice(id_str)) {
                    total_sum += n;
                }
            }
        }
    }

    fclose(fileptr);

    printf("%lld\n", total_sum);
    return 0;
}
