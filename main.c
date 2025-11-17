#include <stdio.h>
#define IN_BOUNDS(x, y) ((x) >= 0 && (x) < n && (y) >= 0 && (y) < n)

void print_13(int *p, int n) {
    int out[n][n];

    int r = 0, c = n - 1;
    int dr = 1, dc = -1; // направление вниз-влево

    for (int idx = 0; idx < n * n; idx++) {
        out[r][c] = *(p + idx);
        int nr = r + dr, nc = c + dc;

        if (IN_BOUNDS(nr, nc)) {
            r = nr;
            c = nc;
            continue;
        }

        if (dr == 1 && dc == -1) {
            if (r == 0 && c == 0) {
                r = n - 1;
                c = n - 1;
            } else if (c == 0) {
                r -= 1;
                dr = -1;
                dc = 1;
            } else if (r == n - 1) {
                r = 0;
                c = c - 1;
            } else if (r == n - 1 && c == n - 1) {
                r = 0;
                c = 0;
            }
        } else {
            if (r == 0 && c == 0) {
                r = n - 1;
                c = n - 1;
            } else if (r == n - 1 && c == n - 1) {
                r = 0;
                c = 0;
            } else if (r == 0) {
                r = n - 1;
                c = c - 1;
            } else if (c == n - 1) {
                r += 1;
                dr = 1;
                dc = -1;
            }
        }
    }

    // Вывод результата
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            printf("%d ", out[i][j]);
        }
        printf("\n");
    }
}


void print_23(int *p, int n) {
    int top = 0, bottom = n - 1;
    int left = 0, right = n - 1;
    int count = 0;

    int out[n][n];
    int *o = out;

    while (top <= bottom && left <= right) {
        // (top, right -> left)
        for (int j = right; j >= left; j--) {
            *(o + top * n + j) = *(p + count);
            count++;
        }
        top++;
        if (top > bottom) break;

        // (top -> bottom, left)
        for (int i = top; i <= bottom; i++) {
            *(o + i * n + left) = *(p + count);
            count++;
        }
        left++;
        if (left > right) break;

        // (left -> right, bottom)
        for (int j = left; j <= right; j++) {
            *(o + bottom * n + j) = *(p + count);
            count++;
        }
        bottom--;
        if (top > bottom) break;

        // (bottom -> top, right)
        for (int i = bottom; i >= top; i--) {
            *(o + i * n + right) = *(p + count);
            count++;
        }
        right--;
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            printf("%d ", *(o + i * n + j));
        }
        printf("\n");
    }
}

void processing_13(int *p, int n) {
    int out[n][n];

    // copy
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            out[i][j] = *(p + i * n + j);
        }
    }

    // Находим максимальный элемент в нижнетреугольной части (j < i)
    int max_in_lower = out[1][0]; // начальный элемент
    for (int i = 1; i < n; i++) {
        for (int j = 0; j < i; j++) {
            if (out[i][j] > max_in_lower) {
                max_in_lower = out[i][j];
            }
        }
    }

    // Умножаем элементы верхнетреугольной части (j > i) на max_in_lower
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            out[i][j] *= max_in_lower;
        }
    }

    // Вывод результата
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            printf("%d ", out[i][j]);
        }
        printf("\n");
    }
}

void processing_23(int *p, int n) {
    int max_val = *p;
    int min_row = 0;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            int val = *(p + i*n + j);
            if (val > max_val) {
                max_val = val;
                min_row = i;
            }
        }
    }

    int sum = 0;
    for (int j = 0; j < n; j++) {
        sum += *(p + min_row * n + j);
    }

    printf("Sum of (%d) row is {%d}", min_row + 1, sum);
}



int main(void) {
    int n;
    scanf("%d", &n);
    int c[n][n];
    int *p = (int *) c;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            scanf("%d", &c[i][j]);
        }
    }

    print_13(p, n);
    printf("\n");

    print_23(p, n);
    printf("\n");

    processing_13(p, n);
    printf("\n");

    processing_23(p, n);

    return 0;
}
