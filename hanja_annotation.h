#ifndef HANJA_ANNOTATION_H
#define HANJA_ANNOTATION_H

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Retain a run's original spelling until its readings have been written. */
struct annotation {
    unsigned char *text;
    size_t length;
    size_t capacity;
};

static bool remember_source(struct annotation *source,
                            const unsigned char *text, size_t length)
{
    if (length > source->capacity - source->length) {
        size_t needed = source->length + length;
        if (needed < source->length)
            return false;
        size_t capacity = source->capacity ? source->capacity : 64;
        while (capacity < needed)
            capacity = capacity <= SIZE_MAX / 2 ? capacity * 2 : needed;
        unsigned char *grown = realloc(source->text, capacity);
        if (grown == NULL)
            return false;
        source->text = grown;
        source->capacity = capacity;
    }
    memcpy(source->text + source->length, text, length);
    source->length += length;
    return true;
}

static bool write_annotation(struct annotation *source)
{
    if (source == NULL || source->length == 0)
        return true;
    bool ok = putchar('(') != EOF
        && fwrite(source->text, 1, source->length, stdout) == source->length
        && putchar(')') != EOF;
    source->length = 0;
    return ok;
}

static bool finish_run(struct annotation *source, const unsigned char *output,
                       size_t *used)
{
    if (source == NULL || source->length == 0)
        return true;
    if (fwrite(output, 1, *used, stdout) != *used)
        return false;
    *used = 0;
    return write_annotation(source);
}
#endif
