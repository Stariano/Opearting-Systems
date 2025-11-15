#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char **argv) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <file_path> <string_to_search>\n", argv[0]);
        return -1;
    }

    const char *file_path = argv[1];
    const char *search_str = argv[2];

    FILE *fp = fopen(file_path, "r");
    if (fp == NULL) {
        perror("fopen");
        return -1;
    }

    char *line = NULL;
    size_t len = 0;
    ssize_t read;
    int found = 0;

    // Use getline to support lines of arbitrary length.
    while ((read = getline(&line, &len, fp)) != -1) {
        if (strstr(line, search_str) != NULL) {
            printf("%s", line);
            found = 1;
        }
    }

    free(line);
    fclose(fp);

    if (!found) {
        printf("%s not found.\n", search_str);
    }

    return 0;
}

