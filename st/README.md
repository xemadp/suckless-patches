# Bidirectional text for st 0.9.3

This patch uses FriBidi to reorder right-to-left text and join Persian and
Arabic letters. It keeps the terminal buffer in logical order for copying
and maps cursor and selection positions to the displayed cells.

## Build and test

Install the usual st build dependencies, FriBidi development files and a
font with Arabic presentation forms. From this directory, run

```sh
curl -fLO https://dl.suckless.org/st/st-0.9.3.tar.gz
tar xf st-0.9.3.tar.gz
cd st-0.9.3
patch -p1 < ../st-bidi-0.9.3.diff
make
cc -I. ../test.c -o test-bidi $(pkg-config --cflags --libs fribidi)
./test-bidi
./st
```

Inside the new terminal, try

```sh
printf '%s\n' 'سلام دنیا' 'العربية 123' 'English فارسی 42' 'עברית'
```

Check letter joining, digit order and copying a word back into the shell.

## Persian and Arabic font

After applying the patch, run `make config.h` if you have no local config.
In `config.h`, change the existing setting or add it if upgrading from
an older config. Rebuild with `make`.

```c
static char *arabicfont = "Vazirmatn";
```

Use a Fontconfig family name. Check the match with `fc-match Vazirmatn`.
The default `NULL` keeps st's regular font selection. A configured face
takes priority for Arabic letters, digits, punctuation and presentation
forms. Missing glyphs use st's normal lookup. One face serves all styles
and follows the main font's pixel size and zoom. Arabic words keep their original cell span.
Letters use font advances within that span. Short words may have extra
space around them and wide glyphs can overlap.

## Limits

Each screen row uses a left-to-right base direction. Rows with double-width
cells keep the original st layout. Joining uses one presentation form per
cell. This does not add ligatures, combining mark storage or support for
zero-width join controls. Selection follows logical ranges, so highlighting
may be discontinuous across direction changes. Applications that already
reorder text can produce incorrect output.
