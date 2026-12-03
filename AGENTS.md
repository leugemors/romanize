# Repository Guide

This project contains four standalone C11 command-line tools for Korean romanization and character readings. `README.md` documents their public options and usage.

## Build and verify

- Run `make` to build all four tools under `build/`. Run `make romanize`, `make cbranah`, `make ctaleh`, or `make cverify` for a single tool. Use the executables in `build/` to verify changes.
- The build uses the checked-in headers directly. If you add or change a local include, update the corresponding Makefile prerequisites, including transitive dependencies.
- There is no automated test suite in this directory. After changing a converter, exercise both quoted-argument and piped UTF-8 input, including annotations and unmapped text. When changing `cverify`, check its output and exit status for both valid and invalid input.

```sh
./build/romanize '안녕하세요'
printf '%s\n' '韓國' | ./build/romanize --hanja
./build/cbranah --hanja '歷史 女子 男女 [khyiw]'
./build/ctaleh --hanja '香港'
./build/cverify '香'
```

## Where to make changes

- `romanize.c` implements the romanization schemes, name modes, and line-based input. `romanize_names.h` contains spelling exceptions and name entries; preserve source references when editing them.
- `hanja_reading.h` implements shared Hanja and TUPA lookup and initial sound rules for `romanize` and `cbranah`. Check both tools after changing it.
- `cbranah.c` and `ctaleh.c` convert text in blocks and share annotation handling in `hanja_annotation.h`. Preserve UTF-8 and token handling across block boundaries.
- `cverify.c` checks both character tables for a single Unicode character. Its `TRUE`/`FALSE` output and `0`/`1` exit statuses form its command-line interface.
- `cbranah_data.h` and `ctaleh_data.h` are generated data. Their header comments name the original inputs, which are absent from this directory. `chars.csv` is separate from the build. Avoid reformatting or regenerating the tables as part of unrelated changes.

Keep the tools dependency-free beyond the C standard library. Update `README.md` when command-line flags, output, or build instructions change.
