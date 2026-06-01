#include <stdio.h>

int main() {

    int a,b,c,d,e,f,g,h;

    scanf("%d %d %d %d %d %d %d %d",
          &a,&b,&c,&d,&e,&f,&g,&h);

    int x1 = a + b;
    int x2 = c + d;
    int x3 = e + f;
    int x4 = g + h;

    int y1 = x1 * x2;
    int y2 = x3 * x4;

    int z = y1 + y2;

    return z;
}
