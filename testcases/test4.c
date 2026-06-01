#include <stdio.h>

int main() {
    int a,b,c;

    scanf("%d %d %d", &a,&b,&c);

    int x = a + b;
    x = x * c;
    x = x - a;

    return x;
}
