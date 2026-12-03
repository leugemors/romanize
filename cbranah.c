/*
 * Build: cc -std=c11 -O3 -Wall -Wextra -Wpedantic cbranah.c -o cbranah
 * Use:   ./cbranah < input.txt > output.txt
 *        ./cbranah '歷史 女子 男女 [khyiw]'
 *
 * A word is a run of listed Hanja, Hangul, and/or TUPA tokens. Variation selectors
 * do not break a word. Only a converted reading at word onset is
 * eligible for the Initial Sound Rule unless prefixed with an underscore.
 */
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "hanja_reading.h"
#include "hanja_annotation.h"

enum {
    BLOCK = 65536,
    LOOKAHEAD = TUPA_MAX + 7
};

static bool convert_block(const unsigned char *input, size_t length,
                          size_t limit, size_t *consumed,
                          struct annotation *source, bool *in_word)
{
    unsigned char output[3 * (BLOCK + LOOKAHEAD)];
    size_t used = 0;
    size_t i = 0;
    while (i < limit) {
        struct hanja_input item = next_hanja(input + i, length - i, in_word);
        uint16_t reading = item.reading;
        if (source != NULL) {
            if (reading > NO_READING && item.original != NULL) {
                if (!remember_source(source, item.original, item.original_width))
                    return false;
            } else if (!finish_run(source, output, &used)) {
                return false;
            }
        }

        if (reading > NO_READING) {
            output[used++] = (unsigned char)(0xe0 | (reading >> 12));
            output[used++] = (unsigned char)(0x80 | ((reading >> 6) & 0x3f));
            output[used++] = (unsigned char)(0x80 | (reading & 0x3f));
        } else {
            memcpy(output + used, input + i, item.width);
            used += item.width;
        }
        i += item.width;
    }
    *consumed = i;
    return fwrite(output, 1, used, stdout) == used;
}

static bool convert_stream(struct annotation *source)
{
    unsigned char input[BLOCK + LOOKAHEAD];
    size_t carry = 0;
    bool in_word = false;
    for (;;) {
        size_t length = carry + fread(input + carry, 1, BLOCK, stdin);
        if (ferror(stdin)) {
            perror("stdin");
            return false;
        }
        bool done = feof(stdin);
        /* Keep enough lookahead to decode any scalar or TUPA token at the block edge. */
        size_t limit = done ? length : (length > LOOKAHEAD ? length - LOOKAHEAD : 0);
        size_t consumed;
        if (!convert_block(input, length, limit, &consumed, source, &in_word))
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
    bool in_word = false;
    while (remaining > 0) {
        size_t limit = remaining > BLOCK ? BLOCK - LOOKAHEAD : remaining;
        size_t available = remaining > BLOCK ? BLOCK : remaining;
        size_t consumed;
        if (!convert_block((const unsigned char *)text, available, limit,
                           &consumed, source, &in_word))
            return false;
        text += consumed;
        remaining -= consumed;
    }
    return write_annotation(source) && putchar('\n') != EOF;
}

int main(int argc, char **argv)
{
    if (argc == 2 && strcmp(argv[1], "--help") == 0) {
        fputs("Convert Hanja and cbranah TUPA tokens to Hangul.\n"
              "\n"
              "Usage:\n"
              "  cbranah [--hanja] [TEXT]\n"
              "  cbranah --help\n"
              "\n"
              "Options:\n"
              "  --hanja    Append the original Hanja to each converted run\n"
              "  --help     Show this help and exit\n"
              "\n"
              "Input:\n"
              "  Supply one quoted UTF-8 argument or read from stdin. Unmapped text\n"
              "  passes through. Prefix a Hanja character or TUPA token with _ to\n"
              "  force the Korean initial sound rule.\n"
              "\n"
              "Examples:\n"
              "  cbranah --hanja '歷史 女子 [khyiw]'\n"
              "  cbranah < input.txt > output.txt\n", stdout);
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
        fputs("Usage: cbranah [--hanja] [TEXT]\n"
              "Try 'cbranah --help' for options and examples.\n", stderr);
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
