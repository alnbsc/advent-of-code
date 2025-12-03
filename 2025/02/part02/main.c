/*
- Invalid Product Ids
- ranges sperated by , first id and last id seperated by -
- any id made only of digits repeated twice eg 55 - 5 twice
- leading zeros are invalid 0101
- Part Two: some sequence of digits repeated at least twice
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int is_repeated_pattern_at_least_twice(const char *s) {
    size_t len = strlen(s);

    for (size_t pattern_len = 1; pattern_len <= len / 2; pattern_len++) {
        if (len % pattern_len != 0) {
            continue;
        }

        size_t repeats = len / pattern_len;
        if (repeats < 2) {
            continue;
        }

        int ok = 1;
        for (size_t i = 0; i < len; i++) {
            if (s[i] != s[i % pattern_len]) {
                ok = 0;
                break;
            }
        }

        if (ok) {
            return 1;
        }
    }

    return 0;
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

        // 11-22
        // 95-115
        // 998-1012
        char *range;
        char *saveptr1;

        for (range = strtok_r(buffer, ",", &saveptr1);
             range != NULL;
             range = strtok_r(NULL, ",", &saveptr1)) {

            if (*range == '\0') continue;

            printf("range: %s\n", range);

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
                printf("Invalid range format\n");
                continue;
            }

            long long start = strtoll(start_str, NULL, 10);
            long long end   = strtoll(end_str, NULL, 10);


            for (long long n = start; n <= end; n++) {
                char id_str[32];
                sprintf(id_str, "%lld", n);

                if (is_repeated_pattern_at_least_twice(id_str)) {
                    printf("  invalid id: %s\n", id_str);
                    total_sum += n;
                }
            }
        }
    }

    fclose(fileptr);

    printf("Sum of all invalid IDs: %lld\n", total_sum);
    return 0;
}