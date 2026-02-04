#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

size_t read_file(const char *file_name, uint8_t *buffer, size_t buffer_size) {
    FILE *fp;

    fp = fopen(file_name, "rb");
    if (!fp) {
        perror("fopen");
        return 0;
    }

    size_t read_bytes = fread(buffer, 1, buffer_size, fp);
    if (ferror(fp)) {
        perror("fread");
    } else if (!feof(fp)) {
        fprintf(stderr, "File too large, max size = %zu\n", buffer_size);
    }

    fclose(fp);
    return read_bytes;
}

int main(int argc, const char **argv) {
    if (argc != 2) {
        printf("Usage: %s [file]\n", argv[0]);
        return EXIT_FAILURE;
    }

    uint8_t buffer[4096];
    memset(buffer, 0, sizeof(buffer));
    int res = read_file(argv[1], buffer, sizeof(buffer));
    if (!res) {
        return EXIT_FAILURE;
    }

    return 0;
}
