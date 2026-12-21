#include <stdio.h>

long long F(long long n) {
    if (n == 1) {
        return 1;
    }
    if (n % 3 == 0) {
        return F(n / 3) + 2;
    }
    return F(n - 1) + 1;
}

int main() {
    int t;
    if (scanf("%d", &t) != 1) {
        return 0;
    }

    for (int x = 1; x <= t; x++) {
        long long n;
        scanf("%lld", &n);
        printf("Case #%d: %lld\n", x, F(n));
    }

    return 0;
}