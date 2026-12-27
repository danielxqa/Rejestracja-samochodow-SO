#include <stdio.h>
#include "common.h"

int main(void)
{
    printf("Dyrektor: start symulacji\n");

    printf("Limit petentow: %d\n",
           MAX_KLIENTOW_BUDYNEK);

    printf("Liczba urzednikow: %d\n",
           LICZBA_URZEDNIKOW);

    printf("Liczba biletomatow: %d\n",
           LICZBA_BILETOMATOW);

    return 0;
}
