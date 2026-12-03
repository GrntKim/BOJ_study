#include <stdio.h>

int main(void) {
  int t;
  scanf("%d", &t);
  for (int i = 0; i < t; i++) {
    int a, b, ans = 1;
    scanf("%d %d", &a, &b);
    a %= 10;
    int l = b % 4 ? b % 4 : 4;
    for (int j = 0; j < l; j++) {
        ans *= a;
        ans %= 10;
    }
    ans = ans ? ans : 10;
    printf("%d\n", ans);
  }
  return 0;
}
