#include <stdio.h>

int findTerm(int n, int a, int b, int c) {
    if (n == 1)
        return a;
    if (n == 2)
        return b;
    if (n == 3)
        return c;
        
    return findTerm(n - 1, a, b, c) +
           findTerm(n - 2, a, b, c) +
           findTerm(n - 3, a, b, c);
}

int main() {
    int n, a, b, c;
    scanf("%d", &n);
    scanf("%d %d %d", &a, &b, &c);

    int result = findTerm(n, a, b, c);
    printf("%d", result);

    return 0;
}

