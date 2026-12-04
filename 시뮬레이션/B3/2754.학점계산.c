#include <stdio.h>

int main(void) {
    char grade[2];
    scanf("%s", grade);

    float ans = 0;
    switch (grade[0]) {
        case 'A':
            ans = 4;
            break;
        case 'B':
            ans = 3;
            break;
        case 'C': 
            ans = 2;
            break;
        case 'D':
            ans = 1;
            break;
        case 'F':
            ans = 0;
            break;
    }

    switch (grade[1]) {
        case '+':
            ans += 0.3;
            break;
        case '-':
            ans -= 0.3;
    }

    printf("%.1f\n", ans);

    return 0;
}