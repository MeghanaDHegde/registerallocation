#include <stdio.h>

int main() {

    int a,b,c,d;

    scanf("%d %d %d %d",
          &a,&b,&c,&d);

    int x1 = a + b;
    int x2 = x1 * c;
    int x3 = x2 / d;
    int x4 = x3 - a;

    return x4;
}
