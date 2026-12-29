// ShopSphere Audit - Levin Anish A (192511223) | gcc shopsphere_short.c -lm
#include <math.h>
#include <stdio.h>
void show(const char *name, double ops) {   // 10^8 ops/s, 600 s window
    printf("%-10s %16.0f ops %12.4f s  %s\n", name, ops, ops / 1e8, ops / 1e8 <= 600 ? "PASS" : "FAIL");
}
int main(void) {
    double n = 1000000, L = log2(n);
    long long m1 = 0, m2 = 0;
    for (int i = 0; i < 1023; i++)          // M1: count pairs, n = 1024
        for (int j = i + 1; j < 1024; j++) m1++;
    for (int i = 1; i < 1024; i *= 2)       // M2: count audits, n = 1024
        for (int j = 0; j < i; j++) m2++;
    int low = 0, high = 999999, s2 = 0;     // S2: binary search, last item
    while (low <= high) {
        s2++;
        low = (low + high) / 2 + 1;
    }
    printf("n=1024: M1 = %lld, M2 = %lld\nn=1000000:\n", m1, m2);
    show("M1", n * (n - 1) / 2);
    show("M2", pow(2, ceil(L)) - 1);
    show("S2", s2);
    show("M4 old", 2 * n * n - n);
    show("M4 new", n * L + n);
    show("M5", n * (L * (L + 1) / 2 + 1));
    show("Report", 3 * n * n + 10 * n * L + 50);
}
