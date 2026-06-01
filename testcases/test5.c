#include <stdio.h>

int main() {

    int a,b,c,d,e;

    scanf("%d %d %d %d %d",
          &a,&b,&c,&d,&e);

    int t1 = a + b;
    int t2 = t1 + c;
    int t3 = t2 + d;
    int t4 = t3 + e;
    int t5 = t4 * a;

    return t5;
}
