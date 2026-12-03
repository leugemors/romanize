![Rithmah logo](https://www.rithmah.com/wp-content/uploads/2026/02/cropped-rlogo-wit-klein.png)

# Korean Romanization and Hanja Tools

Four small C command-line tools for working with UTF-8 Korean text and Chinese characters. Use them to romanize Korean words and names, look up Korean or Cantonese character readings, or check whether both readings are available for a character.

| Tool | What it does |
| --- | --- |
| `romanize` | Converts modern Hangul, supported Hanja, and cbranah TUPA tokens to Latin script. |
| `cbranah` | Converts supported Hanja and cbranah TUPA tokens to their Hangul readings. |
| `ctaleh` | Replaces mapped Chinese characters with tone-numbered Cantonese readings. Adjacent readings are joined without added spaces. |
| `cverify` | Checks whether exactly one UTF-8 character has both a Hangul and a Cantonese reading in the built-in tables. |

## Build

Run `make` with GNU Make and a C11 compiler:

```sh
make
```

Executables are written to `build/`. The reading tables are compiled into the programs, so no external libraries or runtime data files are needed beyond the standard C library.

To build just one tool, use its name as the target, for example `make romanize`. To select a compiler, use `make CC=clang`. Run `make clean` to remove the executables under `build/`.

Run any tool with `--help` to see its usage, options, and examples, for example `./build/cverify --help`.

## Romanize Korean text

```sh
./build/romanize '안녕하세요'           # annyeonghaseyo
./build/romanize --mr '한국'           # han'guk
./build/romanize --yale '한국'         # hankwuk
./build/romanize --wname '김민수'      # Minsoo Kim
```

- `--rr` selects Revised Romanization (the default), `--mr` selects McCune–Reischauer, and `--yale` selects Yale.
- `--name` uses conventional name spellings in family-name-first order. `--wname` puts the given name first and joins its syllables. Use `--rr-name`, `--mr-name`, or `--yale-name` for names in a specific scheme. A space can mark a family-name boundary when the default split is wrong.
- `--hangul` appends the Hangul spelling; `--hanja` also includes supplied Hanja. `--name-dictionary` prints the English-name lookup entries and their approximate ARPAbet pronunciations.
- `--pronounced` accepts Hangul with pronunciation changes already written out. It works with Revised Romanization and McCune–Reischauer, for example `./build/romanize --rr --pronounced '궁물'` → `gungmul`.

Pass the text as one quoted argument or omit it to read from standard input, one line at a time:

```sh
printf '%s\n' '韓國' '歷史' | ./build/romanize --hanja
```

```text
hanguk (한국; 韓國)
yeoksa (역사; 歷史)
```

`romanize` and `cbranah` apply the Korean initial sound rule to eligible readings at the start of a word. Prefix a Hanja character or a bracketed TUPA token such as `[khyiw]` with `_` to apply the rule at that position as well.

## Look up and verify character readings

```sh
./build/cbranah --hanja '歷史 女子 男女 [khyiw]'  # 역사(歷史) 여자(女子) 남녀(男女) 규
./build/ctaleh --hanja '香港'                     # hoeng1gong2(香港)
./build/cverify '香'                              # TRUE (exit status 0)
./build/cverify '香港'                            # FALSE (exit status 1)
```

Both converters accept a quoted argument or read from standard input, for example `./build/ctaleh < input.txt > output.txt`. Their `--hanja` option appends the original characters to each converted run. `cverify` requires one argument containing a single character and returns `FALSE` with exit status 1 for invalid input or a missing reading.

## Source and data

- Each executable has a matching `.c` file. `hanja_reading.h` implements the Hanja and TUPA lookup shared by `romanize` and `cbranah`, and `hanja_annotation.h` handles annotations for `cbranah` and `ctaleh`.
- `cbranah_data.h` and `ctaleh_data.h` are the generated lookup tables included in the build. `romanize_names.h` contains spelling and name lookup tables with references in its comments.
- `chars.csv` lists characters with Hangul and Cantonese readings. The build does not read it or regenerate the headers from it.

## License

The project code is provided under the [MIT License](LICENSE).
