#include <stdio.h>
#include <pthread.h>

void* funkcja(void* arg) {
    int liczba_uzytkownika = *(int*)arg;
    int i = 2, licznik = 0, j, pierwsza;

    while (1) {
        pierwsza = 1;
        for (j = 2; j * j <= i; j++) {
            if (i % j == 0) {
                pierwsza = 0;
                break;
            }
        }
        if (pierwsza) licznik++;
        if (licznik == liczba_uzytkownika) {
            printf("%d-ta liczba pierwsza to: %d\n", liczba_uzytkownika, i);
            break;
        }
        i++;
    }
    return NULL;
}

int main() {
    pthread_t t1;
    int liczba_uzytkownika;

    printf("Podaj numer liczby pierwszej: ");
    scanf("%d", &liczba_uzytkownika);

    pthread_create(&1, NULL, funkcja, &n);
    pthread_join(w, NULL);

    return 0;
}

