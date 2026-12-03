#ifndef HANJA_READING_H
#define HANJA_READING_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "cbranah_data.h"

static bool syllable(uint32_t cp)
{
    return cp >= HANGUL_FIRST && cp <= HANGUL_LAST;
}

static bool hangul(uint32_t cp)
{
    return syllable(cp) || (cp >= 0x1100 && cp <= 0x11ff)
        || (cp >= 0x3131 && cp <= 0x318e)
        || (cp >= 0xa960 && cp <= 0xa97c)
        || (cp >= 0xd7b0 && cp <= 0xd7fb)
        || (cp >= 0xffa0 && cp <= 0xffdc)
        || cp == 0x302e || cp == 0x302f;
}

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
    if (value < minimum || value >= 0x110000
        || (value >= 0xd800 && value <= 0xdfff))
        return 0;
    *cp = value;
    return width;
}

/* Read a case-insensitive bracketed TUPA key and return its full input width. */
static size_t read_tupa(const unsigned char *p, size_t available, uint16_t *reading,
                        const unsigned char **original, size_t *original_width)
{
    char key[TUPA_MAX + 1];
    size_t length = 0;
    while (length < TUPA_MAX && length + 1 < available) {
        unsigned char letter = p[length + 1];
        if (letter >= 'A' && letter <= 'Z')
            letter += 'a' - 'A';
        if (letter < 'a' || letter > 'z')
            break;
        key[length++] = (char)letter;
    }
    size_t end = length + 1;
    if (length == 0 || end >= available)
        return 0;

    const unsigned char *label = NULL;
    size_t label_width = 0;
    if (p[end] == ':' && ++end < available) {
        uint32_t cp;
        label = p + end;
        label_width = decode(label, available - end, &cp);
        if (label_width == 0 || cp == '[' || cp == ']')
            return 0;
        end += label_width;
    }
    if (end >= available || p[end] != ']')
        return 0;
    key[length] = '\0';

    size_t low = 0;
    size_t high = sizeof tupa_readings / sizeof tupa_readings[0];
    while (low < high) {
        size_t mid = low + (high - low) / 2;
        int order = strcmp(key, tupa_readings[mid].key);
        if (order == 0) {
            *reading = tupa_readings[mid].reading;
            *original = label;
            *original_width = label_width;
            return end + 1;
        }
        if (order < 0)
            high = mid;
        else
            low = mid + 1;
    }
    return end + 1;
}

struct hanja_input {
    size_t width;
    uint16_t reading;
    const unsigned char *original;
    size_t original_width;
};

static struct hanja_input read_hanja(const unsigned char *input, size_t length,
                                    uint32_t *cp)
{
    struct hanja_input result = {0};
    *cp = 0;
    if (*input == '[')
        result.width = read_tupa(input, length, &result.reading,
                                 &result.original, &result.original_width);
    if (result.width == 0) {
        result.width = decode(input, length, cp);
        if (result.width == 0) {
            result.width = 1;
            return result;
        }
        result.reading = readings[*cp];
        result.original = input;
        result.original_width = result.width;
    }
    return result;
}

/* Consume a token or scalar, maintaining the converter's word boundary. */
static struct hanja_input next_hanja(const unsigned char *input, size_t length,
                                    bool *in_word)
{
    uint32_t cp;
    bool force_initial = false;
    struct hanja_input result = read_hanja(input, length, &cp);
    if (cp == '_' && length > 1) {
        struct hanja_input marked = read_hanja(input + 1, length - 1, &cp);
        if (marked.reading > NO_READING) {
            result = marked;
            ++result.width;
            force_initial = true;
        } else {
            cp = '_';
        }
    }

    if (result.reading > NO_READING) {
        if (force_initial || !*in_word) {
            uint16_t replacement = initial[result.reading - HANGUL_FIRST];
            if (replacement != 0)
                result.reading = replacement;
        }
        *in_word = true;
    } else if (!((cp >= 0xfe00 && cp <= 0xfe0f)
                 || (cp >= 0xe0100 && cp <= 0xe01ef))) {
        *in_word = result.reading == NO_READING || hangul(cp);
    }
    return result;
}
#endif
