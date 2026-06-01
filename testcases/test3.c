#include <stdio.h>

int main() {
    int a,b,c,d,e,f;

    scanf("%d %d %d %d %d %d",
          &a,&b,&c,&d,&e,&f);

    int x1 = a + b;
    int x2 = c + d;
    int x3 = e + f;

    int x4 = x1 * x2;
    int x5 = x4 + x3;

    return x5;
}
