#include <stdio.h>

int main() {
    int n = 5;
    int result = 1;
    int i;
    for(i = 1; i <= n; i++) {
        result = result * i;
    }
    printf("Factorial of %d: %d\n", n, result);
    return 0;
}
