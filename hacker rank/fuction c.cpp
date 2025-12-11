#include <stdio.h>

// Function to find maximum of two numbers
int max(int a, int b) {
    return (a > b) ? a : b;
}

// Function to find maximum of four numbers
int max_of_four(int a, int b, int c, int d) {
    int max1 = max(a, b);     // max of first two
    int max2 = max(c, d);     // max of last two
    return max(max1, max2);   // max of the two maximums
}

int main() {
    int a, b, c, d;
    scanf("%d %d %d %d", &a, &b, &c, &d);

    printf("%d\n", max_of_four(a, b, c, d));
    return 0;
}


