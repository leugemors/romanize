/*
 * Build: cc -std=c11 -O3 -Wall -Wextra -Wpedantic cverify.c -o cverify
 * Use:   ./cverify '香'
 *
 * The argument must contain exactly one UTF-8 character.
 */
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "cbranah_data.h"
#include "ctaleh_data.h"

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

static bool has_both_readings(const char *text)
{
    size_t length = strlen(text);
    if (length == 0 || length > 4)
        return false;

    uint32_t cp = 0;
    return decode((const unsigned char *)text, length, &cp) == length
        && readings[cp] > NO_READING
        && reading_ids[cp] != 0;
}

int main(int argc, char **argv)
{
    if (argc == 2 && strcmp(argv[1], "--help") == 0) {
        fputs("Check whether a character has both Hangul and Cantonese readings.\n"
              "\n"
              "Usage:\n"
              "  cverify CHARACTER\n"
              "  cverify --help\n"
              "\n"
              "Options:\n"
              "  --help     Show this help and exit\n"
              "\n"
              "Result:\n"
              "  Supply exactly one UTF-8 character as an argument.\n"
              "  TRUE   Exit status 0: both readings are available.\n"
              "  FALSE  Exit status 1: a reading is missing or the input is invalid.\n"
              "\n"
              "Examples:\n"
              "  cverify '香'     # TRUE\n"
              "  cverify '香港'   # FALSE: more than one character\n", stdout);
        return fflush(stdout) == EOF || ferror(stdout);
    }
    bool found = argc == 2 && has_both_readings(argv[1]);
    puts(found ? "TRUE" : "FALSE");
    if (fflush(stdout) == EOF || ferror(stdout)) {
        perror("cverify: stdout");
        return 1;
    }
    return found ? 0 : 1;
}
