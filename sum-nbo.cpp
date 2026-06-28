#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <arpa/inet.h>

uint32_t read_nbo_file(const char* filename) {
    FILE* fp = fopen(filename, "rb");

    if (fp == NULL) {
        printf("file open error: %s\n", filename);
        exit(1);
    }

    uint32_t nbo_value = 0;

    size_t read_size = fread(&nbo_value, 1, sizeof(nbo_value), fp);
    fclose(fp);

    if (read_size != sizeof(nbo_value)) {
        printf("file read error: %s\n", filename);
        exit(1);
    }

    uint32_t value = ntohl(nbo_value);

    return value;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("syntax : sum-nbo <file1> [<file2>...]\n");
        return 1;
    }

    uint32_t sum = 0;

    for (int i = 1; i < argc; i++) {
        uint32_t value = read_nbo_file(argv[i]);

        if (i != 1) {
            printf(" + ");
        }

        printf("%u(0x%08x)", value, value);

        sum += value;
    }

    printf(" = %u(0x%08x)\n", sum, sum);

    return 0;
}
