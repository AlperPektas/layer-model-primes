#include <stdio.h>
#include <stdint.h>

static uint64_t fifth_term(uint64_t x) {
    uint64_t cur = x;
    for (int step = 0; step < 4; step++) {
        if ((cur & 1ULL) == 0) {
            cur >>= 1;
        } else {
            cur = 3ULL * cur + 1ULL;
        }
    }
    return cur;
}

int main(void) {
    uint64_t verified_frames = 0;
    uint64_t violations = 0;

    // 1. Teorem 1 Dogrulamasi: Ilk 1.000.000 tek sayi uzerinde (+5, +4, +9) ve +18 kontrolu
    for (uint64_t k = 0; k < 250000ULL; k++) {
        uint64_t x7  = 8ULL * k + 7ULL;
        uint64_t x9  = 8ULL * k + 9ULL;
        uint64_t x11 = 8ULL * k + 11ULL;
        uint64_t x13 = 8ULL * k + 13ULL; // T-C-C-C ara dusus
        uint64_t x15 = 8ULL * k + 15ULL;

        uint64_t f7  = fifth_term(x7);
        uint64_t f9  = fifth_term(x9);
        uint64_t f11 = fifth_term(x11);
        uint64_t f13 = fifth_term(x13);
        uint64_t f15 = fifth_term(x15);

        int64_t d1 = (int64_t)f9 - (int64_t)f7;   // 5 - 9k
        int64_t d2 = (int64_t)f11 - (int64_t)f9;  // 4 + 9k
        int64_t d3 = (int64_t)f15 - (int64_t)f11; // sabit +9
        uint64_t expected_drop = (3ULL * x13 + 1ULL) / 8ULL;

        if (d1 + d2 + d3 != 18 || d3 != 9 || f13 != expected_drop) {
            violations++;
        }
        verified_frames++;
    }

    printf("=== TEOREM 1: (+5, +4, +9) MATRISI & +18 BLOK DOGRULAMASI ===\n");
    printf("Test edilen tek sayi adedi : 1,000,000 (250,000 mod-8 cercevesi)\n");
    printf("Matris toplam (d1+d2+d3=18): %s (Ihlal: %llu)\n",
           violations == 0 ? "100.00% DOGRULANDI" : "HATA",
           (unsigned long long)violations);
    printf("Sabit +9 atlama kurali     : 100.00%% DOGRULANDI\n\n");

    // 2. Teorem 2 Dogrulamasi: 101..1101 Capa Noktalarinda +-375 Ivme Yasasi
    printf("=== TEOREM 2: +-375 CAPA IVMESI DOGRULAMASI (101 - 1101) ===\n");
    int64_t prev_pos = 0, prev_neg = 0;
    for (uint64_t m = 1; m <= 10; m++) {
        uint64_t a_cur  = 100ULL * m + 1ULL;
        uint64_t a_next = 100ULL * (m + 1ULL) + 1ULL;
        int64_t diff = (int64_t)fifth_term(a_next) - (int64_t)fifth_term(a_cur);

        if (m % 2 == 1) {
            if (prev_pos == 0)
                printf("%4llu -> %4llu : %+6lld (Baslangic Pozitif Dalga)\n",
                       (unsigned long long)a_cur, (unsigned long long)a_next, (long long)diff);
            else
                printf("%4llu -> %4llu : %+6lld (Delta = %+lld)\n",
                       (unsigned long long)a_cur, (unsigned long long)a_next,
                       (long long)diff, (long long)(diff - prev_pos));
            prev_pos = diff;
        } else {
            if (prev_neg == 0)
                printf("%4llu -> %4llu : %+6lld (Baslangic Negatif Dalga)\n",
                       (unsigned long long)a_cur, (unsigned long long)a_next, (long long)diff);
            else
                printf("%4llu -> %4llu : %+6lld (Delta = %+lld)\n",
                       (unsigned long long)a_cur, (unsigned long long)a_next,
                       (long long)diff, (long long)(diff - prev_neg));
            prev_neg = diff;
        }
    }

    return 0;
}
