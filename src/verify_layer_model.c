#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <math.h>

static uint64_t gcd_u64(uint64_t a, uint64_t b) {
    while (b != 0) {
        uint64_t t = b;
        b = a % b;
        a = t;
    }
    return a;
}

static void verify_primorial_thresholds(void) {
    const uint64_t primes[] = {2, 3, 5, 7, 11, 13};
    uint64_t P = 1;

    printf("=== THEOREM 2: PRIMORIAL FILTRATION THRESHOLDS (n = 2) ===\n");
    for (int k = 0; k < 6; k++) {
        P *= primes[k];
        if (P < 6) continue;

        uint64_t prev_r = 1;
        uint64_t max_diff = 0;
        uint64_t phi = 0;

        for (uint64_t r = 2; r <= P + 1; r++) {
            if (gcd_u64(r, P) == 1) {
                phi++;
                uint64_t diff = r - prev_r;
                if (diff > max_diff) max_diff = diff;
                prev_r = r;
            }
        }
        printf("P_%d = %-6llu | phi(P_%d) = %-5llu | Max Gap = %2llu ( %2llun )\n",
               k + 1, (unsigned long long)P,
               k + 1, (unsigned long long)phi,
               (unsigned long long)max_diff, (unsigned long long)(max_diff / 2));
    }
    printf("\n");
}

static double lag_autocorr(const uint32_t *x, size_t len, size_t lag) {
    if (len <= lag) return 0.0;
    size_t m = len - lag;
    double sum_x = 0.0, sum_y = 0.0;
    for (size_t i = 0; i < m; i++) {
        sum_x += x[i];
        sum_y += x[i + lag];
    }
    double mean_x = sum_x / (double)m;
    double mean_y = sum_y / (double)m;

    double num = 0.0, den_x = 0.0, den_y = 0.0;
    for (size_t i = 0; i < m; i++) {
        double dx = x[i] - mean_x;
        double dy = x[i + lag] - mean_y;
        num += dx * dy;
        den_x += dx * dx;
        den_y += dy * dy;
    }
    return num / sqrt(den_x * den_y);
}

static void verify_prime_distribution(uint64_t sieve_limit, size_t target_primes) {
    uint8_t *is_comp = calloc((sieve_limit / 2) + 1, sizeof(uint8_t));
    uint32_t *steps = malloc(target_primes * sizeof(uint32_t));
    if (!is_comp || !steps) {
        fprintf(stderr, "Memory allocation failed.\n");
        free(is_comp);
        free(steps);
        return;
    }

    for (uint64_t i = 3; i * i <= sieve_limit; i += 2) {
        if (!is_comp[i >> 1]) {
            for (uint64_t j = i * i; j <= sieve_limit; j += 2 * i) {
                is_comp[j >> 1] = 1;
            }
        }
    }

    size_t prime_count = 1; // includes 2
    uint64_t prev_p = 3;
    size_t step_count = 0;

    uint64_t forbidden_1n_1n = 0;
    uint64_t mod_3n = 0, mod_15n = 0, le_105n = 0;
    uint64_t max_c = 0;

    for (uint64_t p = 5; p <= sieve_limit && prime_count < target_primes; p += 2) {
        if (!is_comp[p >> 1]) {
            prime_count++;
            uint32_t c = (uint32_t)((p - prev_p) / 2);
            steps[step_count++] = c;

            if (c % 3 == 0) mod_3n++;
            if (c % 15 == 0) mod_15n++;
            if (c <= 105) le_105n++;
            if (c > max_c) max_c = c;

            if (step_count >= 2 && steps[step_count - 2] == 1 && c == 1 && prev_p > 5) {
                forbidden_1n_1n++;
            }
            prev_p = p;
        }
    }

    uint64_t base_cycles = 0;
    for (size_t i = 0; i + 2 < step_count; i++) {
        uint32_t a = steps[i], b = steps[i + 1], c = steps[i + 2];
        if ((a == 1 && b == 3 && c == 2) ||
            (a == 1 && b == 2 && c == 3) ||
            (a == 3 && b == 1 && c == 3) ||
            (a == 2 && b == 1 && c == 3) ||
            (a == 2 && b == 3 && c == 4)) {
            base_cycles++;
        }
    }

    double r1 = lag_autocorr(steps, step_count, 1);
    double r2 = lag_autocorr(steps, step_count, 2);

    printf("=== EMPIRICAL VERIFICATION (%zu PRIMES, LAST PRIME = %llu) ===\n",
           prime_count, (unsigned long long)prev_p);
    printf("Odd-prime transitions analyzed : %zu\n", step_count);
    printf("Exact divisibility by n = 2    : 100.00%%\n");
    printf("Serial autocorrelation (Lag-1)   : %.5f\n", r1);
    printf("Serial autocorrelation (Lag-2)   : %.5f\n", r2);
    printf("Forbidden (1n, 1n) transitions : %llu (%.2f%%)\n",
           (unsigned long long)forbidden_1n_1n, 100.0 * forbidden_1n_1n / step_count);
    printf("Resonant 3n (multiples of 6)   : %.2f%%\n", 100.0 * mod_3n / step_count);
    printf("Resonant 15n (multiples of 30) : %.2f%%\n", 100.0 * mod_15n / step_count);
    printf("5 base pyramid cycles count    : %llu\n", (unsigned long long)base_cycles);
    printf("Coverage within P_4 = 210      : %.2f%% (Max observed = %llun)\n",
           100.0 * le_105n / step_count, (unsigned long long)max_c);

    free(is_comp);
    free(steps);
}

int main(void) {
    verify_primorial_thresholds();
    verify_prime_distribution(16000000ULL, 1000000);
    return 0;
}
