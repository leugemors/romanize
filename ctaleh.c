/*
 * Build: cc -std=c11 -O3 -Wall -Wextra -Wpedantic ctaleh.c -o ctaleh
 * Use:   ./ctaleh '香港'
 *        ./ctaleh < input.txt > output.txt
 *
 * Mapped characters are replaced in place by their tone-numbered readings.
 * All other input bytes are passed through.
 */
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "ctaleh_data.h"
#include "hanja_annotation.h"

enum { BLOCK = 65536, LOOKAHEAD = 3 };

/* Return zero for malformed or incomplete UTF-8. */
static size_t decode(const unsigned char *p, size_t available, uint32_t *cp)
{
    unsigned char lead = p[0];
    if (lead < 0x80) {
        *cp = lead;
        return 1;
    }
    if (lead < 0xc2 || lead > 0xf4)
        return 0;

    size_t width;
    uint32_t value, minimum;
    if (lead < 0xe0) {
        width = 2;
        value = lead & 0x1f;
        minimum = 0x80;
    } else if (lead < 0xf0) {
        width = 3;
        value = lead & 0x0f;
        minimum = 0x800;
    } else {
        width = 4;
        value = lead & 0x07;
        minimum = 0x10000;
    }
    if (available < width)
        return 0;
    for (size_t i = 1; i < width; ++i) {
        if ((p[i] & 0xc0) != 0x80)
            return 0;
        value = (value << 6) | (p[i] & 0x3f);
    }
    if (value < minimum || value >= UNICODE_COUNT
        || (value >= 0xd800 && value <= 0xdfff))
        return 0;
    *cp = value;
    return width;
}

static bool convert_block(const unsigned char *input, size_t length,
                          size_t limit, size_t *consumed,
                          struct annotation *source)
{
    unsigned char output[CANTONESE_MAX * (BLOCK + LOOKAHEAD)];
    size_t used = 0;
    size_t i = 0;

    while (i < limit) {
        uint32_t cp;
        size_t width = decode(input + i, length - i, &cp);
        if (width == 0) {
            if (!finish_run(source, output, &used))
                return false;
            output[used++] = input[i++];
            continue;
        }

        uint16_t id = reading_ids[cp];
        if (id != 0) {
            if (source != NULL && !remember_source(source, input + i, width))
                return false;
            size_t reading_length = cantonese_readings[id].length;
            memcpy(output + used, cantonese_readings[id].text, reading_length);
            used += reading_length;
        } else {
            if (!finish_run(source, output, &used))
                return false;
            memcpy(output + used, input + i, width);
            used += width;
        }
        i += width;
    }

    *consumed = i;
    return fwrite(output, 1, used, stdout) == used;
}

static bool convert_stream(struct annotation *source)
{
    unsigned char input[BLOCK + LOOKAHEAD];
    size_t carry = 0;
    for (;;) {
        size_t length = carry + fread(input + carry, 1, BLOCK, stdin);
        if (ferror(stdin)) {
            perror("stdin");
            return false;
        }
        bool done = feof(stdin);
        /* Keep enough lookahead to decode any scalar at the block edge. */
        size_t limit = done ? length : (length > LOOKAHEAD ? length - LOOKAHEAD : 0);
        size_t consumed;
        if (!convert_block(input, length, limit, &consumed, source))
            return false;
        if (done)
            return write_annotation(source);
        carry = length - consumed;
        memmove(input, input + consumed, carry);
    }
}

static bool convert_argument(const char *text, struct annotation *source)
{
    size_t remaining = strlen(text);
    while (remaining > 0) {
        size_t limit = remaining > BLOCK ? BLOCK - LOOKAHEAD : remaining;
        size_t available = remaining > BLOCK ? BLOCK : remaining;
        size_t consumed;
        if (!convert_block((const unsigned char *)text, available, limit,
                           &consumed, source))
            return false;
        text += consumed;
        remaining -= consumed;
    }
    return write_annotation(source) && putchar('\n') != EOF;
}

int main(int argc, char **argv)
{
    if (argc == 2 && strcmp(argv[1], "--help") == 0) {
        fputs("Look up tone-numbered Cantonese readings for Chinese characters.\n"
              "\n"
              "Usage:\n"
              "  ctaleh [--hanja] [TEXT]\n"
              "  ctaleh --help\n"
              "\n"
              "Options:\n"
              "  --hanja    Append the original characters to each converted run\n"
              "  --help     Show this help and exit\n"
              "\n"
              "Input:\n"
              "  Supply one quoted UTF-8 argument or read from stdin. Adjacent readings\n"
              "  are joined without added spaces. Unmapped text passes through.\n"
              "\n"
              "Examples:\n"
              "  ctaleh --hanja '香港'\n"
              "  ctaleh < input.txt > output.txt\n", stdout);
        return fflush(stdout) == EOF || ferror(stdout);
    }
    int argument = 1;
    struct annotation annotation = {0};
    struct annotation *source = NULL;
    if (argc > argument && strcmp(argv[argument], "--hanja") == 0) {
        source = &annotation;
        ++argument;
    }
    if (argc > argument + 1) {
        fputs("Usage: ctaleh [--hanja] [TEXT]\n"
              "Try 'ctaleh --help' for options and examples.\n", stderr);
        return 1;
    }
    bool ok = argc > argument ? convert_argument(argv[argument], source)
                              : convert_stream(source);
    free(annotation.text);
    if (fflush(stdout) == EOF || ferror(stdout)) {
        perror("stdout");
        return 1;
    }
    return ok ? 0 : 1;
}
