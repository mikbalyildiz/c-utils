# strutil

**English** | [Türkçe](../../../tr/kodlar/strutil/README.md)

The string functions I kept rewriting in every C project, collected in one
header and one source file. No dependencies, C99, tested under
AddressSanitizer.

## Why

The C standard library gives you `strstr` and `strtok`, and leaves the rest
to you: trimming, splitting into an array, safe copying, checked number
parsing. Each of those is ten lines, and each is easy to get subtly wrong
(off-by-one on truncation, `isspace` with a negative `char`, `atoi` silently
returning 0). This library is those ten-line functions, written once and
tested.

## Installation

Copy `include/strutil.h` and `src/strutil.c` into your project, or use CMake:

```cmake
add_subdirectory(c-utils/strutil)
target_link_libraries(your_app PRIVATE strutil)
```

## Quick start

```c
#include <stdio.h>
#include <stdlib.h>
#include "strutil.h"

int main(void)
{
    char line[] = "  Ankara, İzmir, İstanbul  ";

    size_t count;
    char **cities = str_split(str_trim(line), ",", &count);

    for (size_t i = 0; i < count; i++) {
        char *slug = str_slugify(str_trim(cities[i]));
        printf("%s -> %s\n", cities[i], slug);   /* İzmir -> izmir */
        free(slug);
    }
    str_split_free(cities);
    return 0;
}
```

Run the bundled example with `make example`.

## Memory rules

- Functions marked **allocates** return a new buffer; you `free()` it.
- Functions marked **in place** change the buffer you pass and return it.
- Passing `NULL` never crashes: predicates return `false`, everything else
  returns `NULL`.

## API

### Whitespace and searching

| Function | Description |
| --- | --- |
| `str_trim(s)` | Remove leading and trailing whitespace (in place) |
| `str_ltrim(s)` / `str_rtrim(s)` | Trim one side only (in place) |
| `str_starts_with(s, prefix)` | Prefix test |
| `str_ends_with(s, suffix)` | Suffix test |
| `str_contains(s, needle)` | Substring test |
| `str_index_of(s, needle)` | First index or `-1` |
| `str_last_index_of(s, needle)` | Last index or `-1` |
| `str_count(s, needle)` | Non-overlapping occurrences |
| `str_is_blank(s)` | `NULL`, empty or only whitespace |
| `str_strip_chars(s, chars)` | Delete every listed character (in place) |
| `str_collapse_spaces(s)` | Turn whitespace runs into one space (in place) |

### Transformation

| Function | Description |
| --- | --- |
| `str_replace(s, from, to)` | Replace all occurrences (allocates) |
| `str_split(s, delim, &count)` | Split into a `NULL`-terminated array (allocates) |
| `str_split_free(parts)` | Free the result of `str_split` |
| `str_join(parts, count, sep)` | Join with a separator (allocates) |
| `str_to_upper(s)` / `str_to_lower(s)` | ASCII case change (in place) |
| `str_reverse(s)` | Reverse bytes (in place) |
| `str_repeat(s, n)` | Repeat `n` times (allocates) |
| `str_pad_left` / `str_pad_right` / `str_center` | Pad to a width (allocates) |
| `str_slugify(s)` | URL slug, folds Turkish letters (allocates) |

### Safe memory

| Function | Description |
| --- | --- |
| `str_safe_copy(dst, src, size)` | `strlcpy` semantics, always terminates |
| `str_safe_cat(dst, src, size)` | `strlcat` semantics, always terminates |
| `str_dup(s)` | Portable `strdup` |
| `str_ndup(s, n)` | Duplicate at most `n` bytes |

### Checks and numbers

| Function | Description |
| --- | --- |
| `str_is_numeric(s)` | Optional sign followed by digits |
| `str_is_alpha(s)` | Only ASCII letters |
| `str_equals_ignore_case(a, b)` | Case-insensitive comparison |
| `str_to_int` / `str_to_long` / `str_to_double` | Whole-string parse, reports failure |
| `str_from_int(n)` | Integer to string (allocates) |
| `str_utf8_len(s)` | Code points, not bytes |

### Algorithms

| Function | Description |
| --- | --- |
| `str_hex_encode(data, len)` | Bytes to lower-case hex (allocates) |
| `str_hex_decode(hex, &len)` | Hex to bytes (allocates) |
| `str_levenshtein(a, b)` | Edit distance |
| `str_wildcard_match(pattern, s)` | `*` and `?` matching |

## Running the tests

```sh
make test        # builds with -Werror and AddressSanitizer
```

Or with CMake:

```sh
cmake -B build && cmake --build build && ctest --test-dir build
```

## License

MIT, see [LICENSE](../../../LICENSE).
