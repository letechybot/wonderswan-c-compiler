#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#define ROM_SIZE (256 * 1024)

int main(int argc, char *argv[]) {
    if (argc < 3) {
        printf("usage: bin2wsr <input.bin> <output.wsr>\n");
        return 1;
    }

    FILE *in = fopen(argv[1], "rb");
    if (!in) {
        perror("input");
        return 1;
    }

    FILE *out = fopen(argv[2], "wb");
    if (!out) {
        perror("output");
        return 1;
    }

    /* ---- WSR HEADER ---- */
    uint8_t header[16] = {
        'W','S','R',0x1A, // magic
        0x08,            // ROM size = 256 KB
        0x00,            // flags
        0x00,0x00,       // reserved
        0x00,0x00,0x00,0x00,
        0x00,0x00,0x00,0x00
    };

    fwrite(header, 1, 16, out);

    /* ---- COPY PROGRAM ---- */
    uint8_t buffer[1024];
    size_t total = 16;
    size_t read;

    while ((read = fread(buffer, 1, sizeof(buffer), in)) > 0) {
        fwrite(buffer, 1, read, out);
        total += read;
    }

    /* ---- PAD ROM ---- */
    uint8_t pad = 0xFF;
    while (total < ROM_SIZE) {
        fwrite(&pad, 1, 1, out);
        total++;
    }

    fclose(in);
    fclose(out);

    printf("Created %s (%d bytes)\n", argv[2], ROM_SIZE);
    return 0;
}

== LETECHYBOT 2026 ==

== letechybot on GitHub ==

== IMPORTANT assemble compiler into .c and use it to convert data into 8086 assembly ==

== ln 5 changes ROM size (ws color and swancrystal only) ==