/*
 * cc -std=c11 -O2 -Wall -Wextra -Wpedantic romanize.c -o romanize
 *
 * RR: National Institute of Korean Language, Romanization of Korean.
 * MR: McCune and Reischauer, Transactions of the Korea Branch of the RAS (1939).
 * Yale: Samuel E. Martin, A Reference Grammar of Korean (1992), modern spelling.
 */
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "hanja_reading.h"

#define COUNT(a) (sizeof(a) / sizeof((a)[0]))

enum scheme { RR, MR, YALE, NAME };
enum onset { G, GG, N, D, DD, R, M, B, BB, S, SS, SILENT, J, JJ, CH,
             K, T, P, H };
enum coda { OPEN, FG, FGG, FGS, FN, FNJ, FNH, FD, FL, FLG, FLM, FLB,
            FLS, FLT, FLP, FLH, FM, FB, FBS, FS, FSS, FNG, FJ, FCH,
            FK, FT, FP, FH };

struct syllable { int onset, vowel, coda; };
struct spelling { const char *hangul, *latin; };
#include "romanize_names.h"

static const char *const rr_onset[] = {
    "g","kk","n","d","tt","r","m","b","pp","s","ss","","j","jj","ch","k","t","p","h"
};
static const char *const mr_onset[] = {
    "k","kk","n","t","tt","r","m","p","pp","s","ss","","ch","tch","ch'","k'","t'","p'","h"
};
static const char *const yale_onset[] = {
    "k","kk","n","t","tt","l","m","p","pp","s","ss","","c","cc","ch","kh","th","ph","h"
};
static const char *const rr_vowel[] = {
    "a","ae","ya","yae","eo","e","yeo","ye","o","wa","wae","oe","yo","u",
    "wo","we","wi","yu","eu","ui","i"
};
static const char *const mr_vowel[] = {
    "a","ae","ya","yae","ŏ","e","yŏ","ye","o","wa","wae","oe","yo","u",
    "wŏ","we","wi","yu","ŭ","ŭi","i"
};
static const char *const yale_vowel[] = {
    "a","ay","ya","yay","e","ey","ye","yey","o","wa","way","oy","yo","wu",
    "we","wey","wi","yu","u","uy","i"
};
static const char *const yale_coda[] = {
    "","k","kk","ks","n","nc","nh","t","l","lk","lm","lp","ls","lth",
    "lph","lh","m","p","ps","s","ss","ng","c","ch","kh","th","ph","h"
};
static const int final_class[] = {
    OPEN,FG,FG,FG,FN,FN,FN,FD,FL,FG,FM,FL,FL,FL,FB,FL,FM,FB,FB,
    FD,FD,FNG,FD,FD,FG,FD,FB,FD
};
static const char *const plain_final[28] = {
    [OPEN]="", [FG]="k", [FN]="n", [FD]="t", [FL]="l",
    [FM]="m", [FB]="p", [FNG]="ng"
};
static const int part1[28] = {
    [FGS]=FG,[FNJ]=FN,[FNH]=FN,[FLG]=FL,[FLM]=FL,[FLB]=FL,
    [FLS]=FL,[FLT]=FL,[FLP]=FL,[FLH]=FL,[FBS]=FB
};
static const int moved[] = {
    SILENT,G,GG,S,N,J,H,D,R,G,M,B,S,T,P,H,M,B,S,S,SS,SILENT,J,CH,K,T,P,H
};
static const int aspirated[19] = { [G]=K,[D]=T,[B]=P,[J]=CH };

/* These entries encode lexical readings or conventional segmentation that
 * cannot be recovered from an adjacent pair of written syllables. */
static const struct spelling rr_words[] = {
    {"학여울","hangnyeoul"},{"알약","allyak"},{"색연필","saengnyeonpil"},
    {"꽃잎","kkonnip"},{"깻잎","kkaennip"},{"나뭇잎","namunnip"},
    {"솜이불","somnibul"},{"한여름","hannyeoreum"},{"한약","hanyak"},
    {"담요","damnyo"},{"막일","mangnil"},{"물약","mullyak"},
    {"서울역","seoullyeok"},{"국립","gungnip"},{"독립","dongnip"},
    {"협력","hyeomnyeok"},{"생산량","saengsannyang"},
    {"의견란","uigyeonnan"},{"신문로","sinmunno"},{"결단력","gyeoldannyeok"},
    {"묵호","mukho"},{"집현전","jiphyeonjeon"},{"집합","jiphap"},
    {"국화","gukhwa"},{"입학","iphak"},{"축하","chukha"},
    {"백화점","baekhwajeom"},{"독학","dokhak"},{"역할","yeokhal"},
    {"첫인상","cheodinsang"},{"겉옷","geodot"},
    {"중앙","jung-ang"},{"반구대","ban-gudae"},{"세운","se-un"},
    {"해운대","hae-undae"}
};
static const struct spelling mr_words[] = {
    {"학여울","hangnyŏul"},{"알약","allyak"},{"색연필","saengnyŏnp'il"},
    {"꽃잎","kkonnip"},{"깻잎","kkaennip"},{"나뭇잎","namunnip"},
    {"솜이불","somnibul"},{"한여름","hannyŏrŭm"},{"담요","tamnyo"},
    {"막일","mangnil"},{"물약","mullyak"},{"서울역","sŏullyŏk"},
    {"생산량","saengsannyang"},{"의견란","ŭigyŏnnan"},
    {"결단력","kyŏldannyŏk"},{"신문로","sinmunno"},{"속히","sokhi"},
    {"묵호","mukho"},{"집현전","chiphyŏnjŏn"},{"첫인상","ch'ŏdinsang"}
};
static const struct spelling yale_words[] = {
    {"글자","kulqca"}, {"같이","kath.i"}, {"늙은","nulk.un"}
};

static struct syllable components(uint32_t cp)
{
    unsigned offset = cp - HANGUL_FIRST;
    return (struct syllable){offset / 588, offset / 28 % 21, offset % 28};
}

/* Compose the modern conjoining Jamo sequences emitted by Unicode NFD. */
static size_t read_syllable(const unsigned char *text, size_t length, uint32_t *cp)
{
    size_t width = decode(text, length, cp);
    if (width == 0)
        return 0;
    if (*cp >= 0x1100 && *cp <= 0x1112 && width < length) {
        uint32_t vowel;
        size_t v = decode(text + width, length - width, &vowel);
        if (v == 0 || vowel < 0x1161 || vowel > 0x1175)
            return 0;
        *cp = HANGUL_FIRST + (*cp - 0x1100) * 588 + (vowel - 0x1161) * 28;
        width += v;
    }
    if (!syllable(*cp))
        return 0;
    if ((*cp - HANGUL_FIRST) % 28 == 0 && width < length) {
        uint32_t coda;
        size_t c = decode(text + width, length - width, &coda);
        if (c != 0 && coda >= 0x11a8 && coda <= 0x11c2) {
            *cp += coda - 0x11a7;
            width += c;
        }
    }
    return width;
}

static void encode_hangul(unsigned char *out, uint32_t cp)
{
    out[0] = (unsigned char)(0xe0 | (cp >> 12));
    out[1] = (unsigned char)(0x80 | ((cp >> 6) & 0x3f));
    out[2] = (unsigned char)(0x80 | (cp & 0x3f));
}

/* Normalize modern Hangul and use exactly the same Hanja readings as cbranah. */
static char *to_hangul(const char *text, char *original)
{
    size_t length = strlen(text);
    if (length > (SIZE_MAX - 1) / 3)
        return NULL;
    unsigned char *out = malloc(length * 3 + 1);
    if (out == NULL)
        return NULL;

    const unsigned char *input = (const unsigned char *)text;
    size_t i = 0, used = 0, original_used = 0;
    bool in_word = false;
    bool has_source_character = false;
    while (i < length) {
        uint32_t cp;
        size_t width = read_syllable(input + i, length - i, &cp);
        if (width != 0) {
            encode_hangul(out + used, cp);
            used += 3;
            if (original != NULL) {
                memcpy(original + original_used, input + i, width);
                original_used += width;
            }
            i += width;
            in_word = true;
            continue;
        }

        struct hanja_input item = next_hanja(input + i, length - i, &in_word);
        if (item.reading > NO_READING) {
            encode_hangul(out + used, item.reading);
            used += 3;
            if (original != NULL && item.original != NULL) {
                memcpy(original + original_used, item.original, item.original_width);
                original_used += item.original_width;
                has_source_character = true;
            }
        } else {
            memcpy(out + used, input + i, item.width);
            used += item.width;
        }
        i += item.width;
    }
    out[used] = '\0';
    if (original != NULL)
        original[has_source_character ? original_used : 0] = '\0';
    return (char *)out;
}

static const char *lookup(const struct spelling *entries, size_t count,
                          const char *word, size_t width)
{
    for (size_t i = 0; i < count; ++i)
        if (strlen(entries[i].hangul) == width
            && memcmp(entries[i].hangul, word, width) == 0)
            return entries[i].latin;
    return NULL;
}

static bool sonorant(int coda)
{
    return coda == OPEN || coda == FN || coda == FL || coda == FM || coda == FNG;
}

static void change_boundary(struct syllable *left, struct syllable *right)
{
    int c = left->coda;
    int o = right->onset;
    if (o == SILENT) {
        if (c == OPEN || c == FNG)
            return;
        int next = moved[c];
        left->coda = part1[c];
        if (c == FLH) {
            left->coda = OPEN;
            right->onset = R;
        }
        if (next == H)
            return;
        if (right->vowel == 20 && (next == D || next == T))
            next = next == D ? J : CH;
        right->onset = next;
        return;
    }
    if (c == FH || c == FNH || c == FLH) {
        left->coda = part1[c];
        if (aspirated[o] != 0)
            right->onset = aspirated[o];
        else if (o == N && c == FH)
            left->coda = FN;
        return;
    }

    if (o == H && c != OPEN) {
        int base = moved[c];
        int aspirate = aspirated[base];
        if (aspirate == 0 && final_class[c] == FD)
            aspirate = T;
        if (aspirate != 0) {
            right->onset = aspirate == T && right->vowel == 20 ? CH : aspirate;
            left->coda = part1[c];
            return;
        }
    }

    if ((c == FLB && o == B) || (c == FLG && o == G))
        left->coda = FL;
    if (c == FLB && o == T && left->onset == B && left->vowel == 0)
        left->coda = FB;

    c = final_class[left->coda];
    if ((c == FN && o == R) || (c == FL && o == N)) {
        left->coda = FL;
        right->onset = R;
    } else if (o == N || o == M || o == R) {
        if (c == FG)
            left->coda = FNG;
        else if (c == FD)
            left->coda = FN;
        else if (c == FB)
            left->coda = FM;
        if (o == R && c != OPEN && c != FL)
            right->onset = N;
    }
}

static void capitalized(const char *text, bool upper)
{
    if (upper && strncmp(text, "ŏ", strlen("ŏ")) == 0) {
        fputs("Ŏ", stdout);
        text += strlen("ŏ");
    } else if (upper && strncmp(text, "ŭ", strlen("ŭ")) == 0) {
        fputs("Ŭ", stdout);
        text += strlen("ŭ");
    } else if (upper && text[0] >= 'a' && text[0] <= 'z') {
        putchar(text[0] - 'a' + 'A');
        ++text;
    }
    fputs(text, stdout);
}

static void emit_phonetic(struct syllable s, int previous, int written_onset,
                          int written_vowel, enum scheme scheme, bool diaeresis, bool upper)
{
    const char *initial_text = rr_onset[s.onset];
    const char *vowel = rr_vowel[s.vowel];
    if (scheme == MR) {
        initial_text = mr_onset[s.onset];
        vowel = mr_vowel[s.vowel];
        if (previous >= 0 && sonorant(previous)) {
            if (s.onset == G) initial_text = "g";
            if (s.onset == D && previous != FL) initial_text = "d";
            if (s.onset == B) initial_text = "b";
            if (s.onset == J) initial_text = "j";
        }
        if (previous == FN && s.onset == G)
            initial_text = "'g";
        if (s.onset == S && s.vowel == 16)
            initial_text = "sh";
        bool yotized = vowel[0] == 'y' && s.vowel != 3;
        if (previous < 0 && (s.onset == R || s.onset == N))
            initial_text = yotized || s.vowel == 20 ? "" : "n";
        if (yotized && (s.onset == D || s.onset == T)) {
            initial_text = s.onset == T ? "ch'" : strcmp(initial_text, "d") == 0 ? "j" : "ch";
            ++vowel;
        } else if (yotized && (s.onset == CH || s.onset == J || s.onset == JJ
                               || s.onset == S || s.onset == SS))
            ++vowel;
        if (written_vowel == 19 && written_onset != SILENT)
            vowel = "i";
    }
    if (s.onset == R && previous == FL)
        initial_text = "l";
    capitalized(initial_text, upper);
    capitalized(diaeresis ? "ë" : vowel, upper && *initial_text == '\0');
    fputs(plain_final[final_class[s.coda]], stdout);
}

static bool labial_onset(int onset)
{
    return onset == M || onset == B || onset == BB || onset == P;
}

static bool yale_boundary(struct syllable previous, struct syllable next)
{
    if (next.onset == SILENT)
        return previous.coda != OPEN
            || ((previous.vowel == 0 || previous.vowel == 4 || previous.vowel == 8
                || previous.vowel == 18
                || (previous.vowel == 13 && labial_onset(previous.onset)))
                && (next.vowel == 2 || next.vowel == 6 || next.vowel == 7
                    || next.vowel == 12 || next.vowel == 17));
    return (previous.coda == FG && next.onset == G)
        || (previous.coda == FD && next.onset == D)
        || (previous.coda == FB && next.onset == B)
        || (previous.coda == FS && next.onset == S)
        || (previous.coda == FJ && next.onset == J)
        || (next.onset == H && (previous.coda == FG || previous.coda == FD
                               || previous.coda == FB || previous.coda == FJ));
}

static void emit_yale(struct syllable s, bool upper)
{
    const char *onset = yale_onset[s.onset];
    capitalized(onset, upper);
    capitalized(s.vowel == 13 && labial_onset(s.onset) ? "u" : yale_vowel[s.vowel],
                upper && *onset == '\0');
    fputs(yale_coda[s.coda], stdout);
}

static void word(const char *text, size_t width, enum scheme scheme, bool pronounced, bool upper)
{
    const char *exception;
    if (scheme == YALE)
        exception = lookup(yale_words, COUNT(yale_words), text, width);
    else if (scheme == MR)
        exception = lookup(mr_words, COUNT(mr_words), text, width);
    else
        exception = lookup(rr_words, COUNT(rr_words), text, width);
    if (!pronounced && exception != NULL) {
        capitalized(exception, upper);
        return;
    }

    const unsigned char *p = (const unsigned char *)text;
    uint32_t cp = 0;
    decode(p, width, &cp);
    struct syllable current = components(cp);
    struct syllable written = current;
    int previous = -1;
    bool diaeresis = false;
    for (size_t offset = 3; offset < width; offset += 3) {
        decode(p + offset, width - offset, &cp);
        struct syllable next = components(cp);
        struct syllable next_written = next;
        if (scheme == YALE) {
            emit_yale(current, upper);
            if (yale_boundary(current, next))
                putchar('.');
        } else {
            if (!pronounced)
                change_boundary(&current, &next);
            emit_phonetic(current, previous, written.onset, written.vowel, scheme, diaeresis, upper);
            diaeresis = scheme == MR && current.coda == OPEN && next.onset == SILENT
                && (current.vowel == 0 || current.vowel == 8) && next.vowel == 5;
        }
        upper = false;
        previous = final_class[current.coda];
        current = next;
        written = next_written;
    }
    if (scheme == YALE)
        emit_yale(current, upper);
    else
        emit_phonetic(current, previous, written.onset, written.vowel, scheme, diaeresis, upper);
}

static void emit_name_part(const char *text, bool upper, bool surname_initial)
{
    if (surname_initial && (text[0] == 'G' || text[0] == 'g')) {
        putchar('K');
        ++text;
        upper = false;
    }
    capitalized(text, upper);
}

enum { ENGLISH_AE = 1, ENGLISH_E = 5, HANGUL_CODA_COUNT = 28 };

/* Merge the two vowels for English-name lookup only. */
static uint32_t english_name_key(uint32_t cp)
{
    if (components(cp).vowel == ENGLISH_AE)
        cp += (ENGLISH_E - ENGLISH_AE) * HANGUL_CODA_COUNT;
    return cp;
}

static const struct english_entry *english_name_match(
    const struct english_entry *entries, size_t count, const char *text, size_t width)
{
    const struct english_entry *best = NULL;
    size_t best_changes = SIZE_MAX;
    for (size_t i = 0; i < count; ++i) {
        const struct english_entry *entry = &entries[i];
        if (strlen(entry->hangul) != width)
            continue;

        size_t offset = 0;
        size_t changes = 0;
        for (; offset < width; offset += 3) {
            uint32_t input = 0, candidate = 0;
            decode((const unsigned char *)text + offset, 3, &input);
            decode((const unsigned char *)entry->hangul + offset, 3, &candidate);
            uint32_t key = english_name_key(candidate);
            if (english_name_key(input) != key)
                break;
            changes += candidate != key;
        }

        /* Resolve collisions the same way regardless of the input spelling. */
        if (offset == width && changes < best_changes) {
            best = entry;
            best_changes = changes;
            if (changes == 0)
                break;
        }
    }
    return best;
}

static void name_syllable(const char *text, bool upper, bool traditional,
                          bool surname_initial)
{
    if (traditional) {
        const struct english_entry *entry = english_name_match(
            english_name_dictionary, COUNT(english_name_dictionary), text, 3);
        if (entry != NULL) {
            emit_name_part(entry->spelling, upper, surname_initial);
            return;
        }
    }

    uint32_t cp = 0;
    decode((const unsigned char *)text, 3, &cp);
    struct syllable s = components(traditional ? english_name_key(cp) : cp);
    const char *onset = rr_onset[s.onset];
    const char *vowel = rr_vowel[s.vowel];
    if (traditional) {
        if (s.onset == G && (s.vowel == 6 || s.vowel == 9
                            || s.vowel == 14 || s.vowel == 17))
            onset = "k";
        if (s.onset == S && s.vowel == 20)
            onset = "sh";
        switch (s.vowel) {
        case 0: if (s.onset == SILENT) vowel = "ah"; break;
        case 4: vowel = s.onset == SILENT ? "uh" : "u"; break;
        case 6: vowel = s.onset == G ? "yu" : s.onset == SILENT ? "yeo" : "yu"; break;
        case 8: if (s.onset == SILENT) vowel = "oh"; break;
        case 11: if (s.coda == OPEN) vowel = "oi"; break;
        case 13: vowel = s.onset == SILENT ? "woo" : "oo"; break;
        case 17: vowel = s.onset == G ? "yu" : "yoo"; break;
        case 19: vowel = s.onset == SILENT ? "eui" : "ee"; break;
        default: break;
        }
    }
    emit_name_part(*onset ? onset : vowel, upper, surname_initial);
    if (*onset)
        fputs(vowel, stdout);
    fputs(plain_final[final_class[s.coda]], stdout);
}

static const char *english_given_name(const char *text, size_t width)
{
    const struct english_entry *entry = english_name_match(
        english_given_names, COUNT(english_given_names), text, width);
    return entry != NULL ? entry->spelling : NULL;
}

static void given_name(const char *text, size_t width, bool traditional, bool hyphenate)
{
    const char *english = traditional ? english_given_name(text, width) : NULL;
    if (english != NULL) {
        fputs(english, stdout);
        return;
    }
    for (size_t i = 0; i < width; i += 3) {
        if (hyphenate && i != 0)
            putchar('-');
        name_syllable(text + i, i == 0, traditional, false);
    }
}

static bool name(char *text, enum scheme scheme, bool western_order)
{
    bool traditional = scheme == NAME;
    /* A separator after the family name takes precedence over inference. */
    size_t family = 0;
    size_t used = 0;
    for (size_t i = 0, length = strlen(text); i < length;) {
        if (text[i] == ' ' || text[i] == '\t' || text[i] == '-') {
            if (family == 0 && used > 0)
                family = used;
            ++i;
            continue;
        }
        uint32_t cp;
        size_t width = decode((const unsigned char *)text + i, length - i, &cp);
        if (width == 0 || !syllable(cp))
            return false;
        memmove(text + used, text + i, width);
        used += width;
        i += width;
    }
    if (used == 0)
        return false;
    text[used] = '\0';

    if (traditional && family == 0) {
        const char *english = english_given_name(text, used);
        if (english != NULL) {
            fputs(english, stdout);
            return true;
        }
    }

    if (family == 0) {
        family = 3;
        if (used >= 9 && lookup(family_names, COUNT(family_names), text, 6) != NULL)
            family = 6;
    }
    if (scheme == MR || scheme == YALE) {
        word(text, family, scheme, false, true);
        if (family < used) {
            putchar(' ');
            word(text + family, used - family, scheme, false, true);
        }
        return true;
    }

    if (western_order && family < used) {
        given_name(text + family, used - family, traditional, false);
        putchar(' ');
    }
    const char *known = traditional ? lookup(family_names, COUNT(family_names), text, family) : NULL;
    if (known != NULL)
        emit_name_part(known, true, true);
    else
        for (size_t i = 0; i < family; i += 3)
            name_syllable(text + i, i == 0, traditional, traditional && i == 0);

    if (!western_order && family < used) {
        putchar(' ');
        given_name(text + family, used - family, traditional, traditional);
    }
    return true;
}

static void romanize_words(const char *text, enum scheme scheme, bool pronounced)
{
    const unsigned char *p = (const unsigned char *)text;
    size_t remaining = strlen(text);
    while (remaining > 0) {
        uint32_t cp;
        size_t width = decode(p, remaining, &cp);
        if (width != 0 && syllable(cp)) {
            while (width < remaining) {
                size_t next = decode(p + width, remaining - width, &cp);
                if (next == 0 || !syllable(cp))
                    break;
                width += next;
            }
            word((const char *)p, width, scheme, pronounced, false);
        } else {
            if (width == 0)
                width = 1;
            fwrite(p, 1, width, stdout);
        }
        p += width;
        remaining -= width;
    }
}

enum script_annotation { NO_ANNOTATION, ANNOTATE_HANGUL, ANNOTATE_HANJA };

struct options {
    enum scheme scheme;
    bool personal, western_order, pronounced;
    enum script_annotation annotation;
};

static int romanize_line(const char *input, struct options options, size_t line)
{
    char *original = options.annotation == ANNOTATE_HANJA ? malloc(strlen(input) + 1) : NULL;
    char *text = options.annotation == ANNOTATE_HANJA && original == NULL
        ? NULL : to_hangul(input, original);
    if (text == NULL) {
        free(original);
        fputs("romanize: could not allocate input buffer\n", stderr);
        return 1;
    }

    bool valid = true;
    if (options.scheme == NAME || options.personal)
        valid = (line != 0 && *text == '\0')
            || name(text, options.scheme, options.western_order);
    else
        romanize_words(text, options.scheme, options.pronounced);
    if (valid && options.annotation != NO_ANNOTATION && *text != '\0') {
        printf(" (%s", text);
        if (original != NULL && *original != '\0')
            printf("; %s", original);
        putchar(')');
    }
    free(text);
    free(original);
    if (!valid) {
        if (line != 0)
            fprintf(stderr, "romanize: line %zu: expected one Korean personal name\n", line);
        else
            fputs("romanize: expected one Korean personal name\n", stderr);
        return 2;
    }
    return putchar('\n') == EOF || ferror(stdout);
}

static int romanize_stdin(struct options options)
{
    size_t capacity = 256;
    size_t length = 0;
    size_t line = 1;
    char *input = malloc(capacity);
    if (input == NULL) {
        fputs("romanize: could not allocate input buffer\n", stderr);
        return 1;
    }

    int status = 0;
    for (;;) {
        int byte = getchar();
        if (byte == EOF && ferror(stdin)) {
            perror("romanize: stdin");
            status = 1;
            break;
        }
        if (byte == EOF || byte == '\n') {
            if (byte == EOF && length == 0)
                break;
            if (length != 0 && input[length - 1] == '\r')
                --length;
            input[length] = '\0';
            status = romanize_line(input, options, line++);
            if (status != 0 || byte == EOF)
                break;
            length = 0;
            continue;
        }
        if (byte == '\0') {
            fprintf(stderr, "romanize: line %zu: unexpected NUL byte\n", line);
            status = 2;
            break;
        }
        if (length == capacity - 1) {
            char *grown = capacity <= SIZE_MAX / 2 ? realloc(input, capacity * 2) : NULL;
            if (grown == NULL) {
                fputs("romanize: could not allocate input buffer\n", stderr);
                status = 1;
                break;
            }
            input = grown;
            capacity *= 2;
        }
        input[length++] = (char)byte;
    }
    free(input);
    return status;
}

static void help(void)
{
    fputs("Romanize Korean text and personal names.\n"
          "\n"
          "Usage:\n"
          "  romanize [MODE] [OPTIONS] [--] [TEXT]\n"
          "  romanize --name-dictionary\n"
          "  romanize --help\n"
          "\n"
          "Modes (choose one):\n"
          "  --rr                        Revised Romanization (default)\n"
          "  --mr, --mccune-reischauer   McCune-Reischauer\n"
          "  --yale                      Yale\n"
          "  --name                      Conventional names, family name first\n"
          "  --wname                     Given name first; join its syllables\n"
          "  --rr-name                   Names in Revised Romanization\n"
          "  --mr-name                   Names in McCune-Reischauer\n"
          "  --yale-name                 Names in Yale\n"
          "\n"
          "Options:\n"
          "  --hangul                    Append the Hangul spelling\n"
          "  --hanja                     Append Hangul and any supplied Hanja\n"
          "  --pronounced                Input is already in its pronounced form (RR/MR)\n"
          "  --name-dictionary           List English-name spellings and pronunciations\n"
          "  --help                      Show this help and exit\n"
          "\n"
          "Input:\n"
          "  Supply one quoted UTF-8 argument or read one line at a time from stdin.\n"
          "  Input can contain modern Hangul, Hanja, and TUPA tokens such as [khyiw].\n"
          "  Prefix a Hanja character or TUPA token with _ to force the initial sound\n"
          "  rule. In name modes, use a space to mark an unusual family-name boundary.\n"
          "  English-name lookup treats ㅔ and ㅐ alike, preferring ㅔ on conflicts.\n"
          "\n"
          "Examples:\n"
          "  romanize --hanja '韓國'\n"
          "  romanize --wname '김민수'\n"
          "  printf '%s\\n' '한국' '역사' | romanize --mr\n",
          stdout);
}

static int usage_error(void)
{
    fputs("Usage: romanize [MODE] [OPTIONS] [--] [TEXT]\n"
          "Try 'romanize --help' for available modes and examples.\n", stderr);
    return 2;
}

static void print_name_entries(const struct english_entry *entries, size_t count)
{
    for (size_t i = 0; i < count; ++i) {
        const char *hangul = entries[i].hangul;
        const struct english_entry *effective =
            english_name_match(entries, count, hangul, strlen(hangul));
        printf("%s\t%s\t%s\n", hangul, effective->spelling, effective->phones);
    }
}

int main(int argc, char **argv)
{
    if (argc == 2 && strcmp(argv[1], "--help") == 0) {
        help();
        return fflush(stdout) == EOF || ferror(stdout);
    }
    if (argc == 2 && strcmp(argv[1], "--name-dictionary") == 0) {
        puts("Hangul\tSpelling\tApproximate English pronunciation (ARPAbet)");
        print_name_entries(english_name_dictionary, COUNT(english_name_dictionary));
        print_name_entries(english_given_names, COUNT(english_given_names));
        return fflush(stdout) == EOF;
    }

    struct options options = {0};
    bool scheme_selected = false;
    int arg = 1;
    while (arg < argc && strncmp(argv[arg], "--", 2) == 0) {
        const char *option = argv[arg++];
        if (strcmp(option, "--") == 0)
            break;
        if (strcmp(option, "--hangul") == 0) {
            if (options.annotation == NO_ANNOTATION)
                options.annotation = ANNOTATE_HANGUL;
            continue;
        }
        if (strcmp(option, "--hanja") == 0) {
            options.annotation = ANNOTATE_HANJA;
            continue;
        }
        if (strcmp(option, "--pronounced") == 0) {
            options.pronounced = true;
            continue;
        }
        if (scheme_selected)
            return usage_error();
        scheme_selected = true;
        if (strcmp(option, "--mr") == 0 || strcmp(option, "--mccune-reischauer") == 0)
            options.scheme = MR;
        else if (strcmp(option, "--yale") == 0)
            options.scheme = YALE;
        else if (strcmp(option, "--name") == 0 || strcmp(option, "--wname") == 0) {
            options.scheme = NAME;
            options.western_order = strcmp(option, "--wname") == 0;
        } else if (strcmp(option, "--rr-name") == 0)
            options.personal = true;
        else if (strcmp(option, "--mr-name") == 0) {
            options.scheme = MR;
            options.personal = true;
        } else if (strcmp(option, "--yale-name") == 0) {
            options.scheme = YALE;
            options.personal = true;
        } else if (strcmp(option, "--rr") != 0)
            return usage_error();
    }
    if (argc > arg + 1 || (options.pronounced
        && (options.personal || options.scheme == NAME || options.scheme == YALE)))
        return usage_error();

    int status = argc > arg ? romanize_line(argv[arg], options, 0)
                            : romanize_stdin(options);
    if (fflush(stdout) == EOF || ferror(stdout))
        return 1;
    return status;
}
