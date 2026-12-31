# strutil

[English](../../../en/code/strutil/README.md) | **Türkçe**

Her C projesinde yeniden yazdığım string fonksiyonlarını tek bir başlık ve
tek bir kaynak dosyada topladım. Bağımlılık yok, C99 uyumlu, testler
AddressSanitizer altında çalışıyor.

## Neden

C'nin standart kütüphanesi size `strstr` ve `strtok` verir, gerisini size
bırakır: kırpma, diziye bölme, güvenli kopyalama, kontrollü sayı okuma.
Bunların her biri on satırlık iştir ve her biri ince bir hataya çok açıktır
(kesmede bir eksik/fazla, negatif `char` ile `isspace`, sessizce 0 döndüren
`atoi`). Bu kütüphane o on satırlık fonksiyonların bir kere yazılıp test
edilmiş hâlidir.

## Kurulum

`include/strutil.h` ve `src/strutil.c` dosyalarını projenize kopyalayın ya
da CMake kullanın:

```cmake
add_subdirectory(c-utils/strutil)
target_link_libraries(your_app PRIVATE strutil)
```

## Hızlı başlangıç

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

Örnek programı `make example` ile çalıştırabilirsiniz.

## Bellek kuralları

- **Bellek ayırır** diye belirtilen fonksiyonlar yeni bir tampon döndürür;
  onu siz `free()` edersiniz.
- **Yerinde** diye belirtilen fonksiyonlar verdiğiniz tamponu değiştirir ve
  onu geri döndürür.
- `NULL` vermek hiçbir zaman çökmeye yol açmaz: doğru/yanlış sorgular
  `false`, diğerleri `NULL` döndürür.

## API

### Boşluklar ve arama

| Fonksiyon | Açıklama |
| --- | --- |
| `str_trim(s)` | Baştaki ve sondaki boşlukları siler (yerinde) |
| `str_ltrim(s)` / `str_rtrim(s)` | Yalnızca bir taraftan kırpar (yerinde) |
| `str_starts_with(s, prefix)` | Belirtilen önekle başlıyor mu |
| `str_ends_with(s, suffix)` | Belirtilen sonekle bitiyor mu |
| `str_contains(s, needle)` | Alt metni içeriyor mu |
| `str_index_of(s, needle)` | İlk konum ya da `-1` |
| `str_last_index_of(s, needle)` | Son konum ya da `-1` |
| `str_count(s, needle)` | Çakışmayan tekrar sayısı |
| `str_is_blank(s)` | `NULL`, boş ya da yalnızca boşluk mu |
| `str_strip_chars(s, chars)` | Listelenen tüm karakterleri siler (yerinde) |
| `str_collapse_spaces(s)` | Art arda boşlukları tek boşluğa indirir (yerinde) |

### Dönüştürme

| Fonksiyon | Açıklama |
| --- | --- |
| `str_replace(s, from, to)` | Tüm tekrarları değiştirir (bellek ayırır) |
| `str_split(s, delim, &count)` | `NULL` ile biten bir diziye böler (bellek ayırır) |
| `str_split_free(parts)` | `str_split` sonucunu serbest bırakır |
| `str_join(parts, count, sep)` | Ayraçla birleştirir (bellek ayırır) |
| `str_to_upper(s)` / `str_to_lower(s)` | ASCII büyük/küçük harf dönüşümü (yerinde) |
| `str_reverse(s)` | Baytları ters çevirir (yerinde) |
| `str_repeat(s, n)` | `n` kez tekrarlar (bellek ayırır) |
| `str_pad_left` / `str_pad_right` / `str_center` | Belirli genişliğe doldurur (bellek ayırır) |
| `str_slugify(s)` | URL slug'ı üretir, Türkçe harfleri sadeleştirir (bellek ayırır) |

### Güvenli bellek

| Fonksiyon | Açıklama |
| --- | --- |
| `str_safe_copy(dst, src, size)` | `strlcpy` davranışı, her zaman sonlandırır |
| `str_safe_cat(dst, src, size)` | `strlcat` davranışı, her zaman sonlandırır |
| `str_dup(s)` | Taşınabilir `strdup` |
| `str_ndup(s, n)` | En fazla `n` baytı kopyalar |

### Kontroller ve sayılar

| Fonksiyon | Açıklama |
| --- | --- |
| `str_is_numeric(s)` | İsteğe bağlı işaret ve ardından rakamlar |
| `str_is_alpha(s)` | Yalnızca ASCII harfler |
| `str_equals_ignore_case(a, b)` | Büyük/küçük harf duyarsız karşılaştırma |
| `str_to_int` / `str_to_long` / `str_to_double` | Metnin tamamını okur, hatayı bildirir |
| `str_from_int(n)` | Tamsayıyı metne çevirir (bellek ayırır) |
| `str_utf8_len(s)` | Bayt değil, karakter (code point) sayısı |

### Algoritmalar

| Fonksiyon | Açıklama |
| --- | --- |
| `str_hex_encode(data, len)` | Baytları küçük harfli hex'e çevirir (bellek ayırır) |
| `str_hex_decode(hex, &len)` | Hex'i baytlara çevirir (bellek ayırır) |
| `str_levenshtein(a, b)` | Düzenleme (edit) mesafesi |
| `str_wildcard_match(pattern, s)` | `*` ve `?` ile eşleştirme |

## Testleri çalıştırma

```sh
make test        # -Werror ve AddressSanitizer ile derler
```

Ya da CMake ile:

```sh
cmake -B build && cmake --build build && ctest --test-dir build
```

## Lisans

MIT, ayrıntılar için [LICENSE](../../../LICENSE).
