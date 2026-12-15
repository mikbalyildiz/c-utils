/* strutil'e kısa bir tur. `make example` ile derleyin. */
#include <stdio.h>
#include <stdlib.h>

#include "strutil.h"

int main(void)
{
    char input[] = "   Ankara, İzmir,  İstanbul ,Erzurum   ";

    str_trim(input);
    printf("trimmed : \"%s\"\n", input);

    size_t count = 0;
    char **cities = str_split(input, ",", &count);
    for (size_t i = 0; i < count; i++) {
        char *slug = str_slugify(str_trim(cities[i]));
        printf("city %zu  : %-10s -> %s\n", i + 1, cities[i], slug);
        free(slug);
    }

    char *joined = str_join((const char *const *)cities, count, " / ");
    printf("joined  : %s\n", joined);
    free(joined);
    str_split_free(cities);

    char *padded = str_pad_left("42", 6, '0');
    printf("invoice : INV-%s\n", padded);
    free(padded);

    printf("distance: kitten -> sitting = %zu\n",
           str_levenshtein("kitten", "sitting"));
    return 0;
}
