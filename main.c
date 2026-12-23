#include <stdio.h>

void print_matrix(const int *matrix, int n) {
    for (int row = 0; row < n; row++) {
        for (int col = 0; col < n; col++) {
            printf("%d ", *(matrix + row * n + col));
        }
        printf("\n");
    }
}

// 13.1 - Диагональный обход
void print_diagonal(const int *matrix, int n) {
    int result[n * n];
    int index = 0;
    int down = 1;

    // Побочная диагональ и верхняя левая часть
    for (int sum = n - 1; sum >= 0; sum--) {
        if (down) {
            for (int row = 0; row <= sum; row++) {
                int col = sum - row;
                *(result + row * n + col) = *(matrix + index++);
            }
        } else {
            for (int row = sum; row >= 0; row--) {
                int col = sum - row;
                *(result + row * n + col) = *(matrix + index++);
            }
        }
        down = !down;
    }

    // Нижняя правая часть
    for (int sum = 2 * n - 2; sum >= n; sum--) {
        int first_row = sum - n + 1;
        int last_row = n - 1;

        if (down) {
            for (int row = first_row; row <= last_row; row++) {
                int col = sum - row;
                *(result + row * n + col) = *(matrix + index++);
            }
        } else {
            for (int row = last_row; row >= first_row; row--) {
                int col = sum - row;
                *(result + row * n + col) = *(matrix + index++);
            }
        }
        down = !down;
    }

    print_matrix(result, n);
}

// 13.2 - Умножение верхней треугольной части на максимальный элемент нижней треугольной части
void multiply_upper_triangle(const int *matrix, int n) {
    int result[n * n];

    for (int i = 0; i < n * n; i++) {
        *(result + i) = *(matrix + i);
    }

    if (n < 2) {
        print_matrix(result, n);
        return;
    }

    // Поиск максимума под главной диагональю
    int lower_max = *(matrix + n);

    for (int row = 1; row < n; row++) {
        for (int col = 0; col < row; col++) {
            int value = *(matrix + row * n + col);

            if (value > lower_max) {
                lower_max = value;
            }
        }
    }

    // Умножение элементов над главной диагональю
    for (int row = 0; row < n; row++) {
        for (int col = row + 1; col < n; col++) {
            *(result + row * n + col) *= lower_max;
        }
    }

    print_matrix(result, n);
}

// 23.1 - Спиральный обход
void print_spiral(const int *matrix, int n) {
    int result[n * n];
    int index = 0;

    int top = 0;
    int bottom = n - 1;
    int left = 0;
    int right = n - 1;

    while (top <= bottom && left <= right) {
        // Справа налево
        for (int col = right; col >= left; col--) {
            *(result + top * n + col) = *(matrix + index++);
        }
        top++;
        if (top > bottom) {
            break;
        }

        // Сверху вниз
        for (int row = top; row <= bottom; row++) {
            *(result + row * n + left) = *(matrix + index++);
        }
        left++;
        if (left > right) {
            break;
        }

        // Слева направо
        for (int col = left; col <= right; col++) {
            *(result + bottom * n + col) = *(matrix + index++);
        }
        bottom--;
        if (top > bottom) {
            break;
        }

        // Снизу вверх
        for (int row = bottom; row >= top; row--) {
            *(result + row * n + right) = *(matrix + index++);
        }
        right--;
    }

    print_matrix(result, n);
}

// 23.2 - Сумма элементов строки с максимальным элементом
void print_max_row_sum(const int *matrix, int n) {
    int max_value = *matrix;
    int max_row = 0;

    for (int row = 0; row < n; row++) {
        for (int col = 0; col < n; col++) {
            int value = *(matrix + row * n + col);

            if (value > max_value) {
                max_value = value;
                max_row = row;
            }
        }
    }

    int sum = 0;

    for (int col = 0; col < n; col++) {
        sum += *(matrix + max_row * n + col);
    }

    printf("Sum of (%d) row is {%d}\n", max_row + 1, sum);
}

int main(void) {
    int n;

    if (scanf("%d", &n) != 1 || n <= 0) {
        return 1;
    }

    int matrix[n * n];

    for (int row = 0; row < n; row++) {
        for (int col = 0; col < n; col++) {
            if (scanf("%d", matrix + row * n + col) != 1) {
                return 1;
            }
        }
    }

    // 13.1
    print_diagonal(matrix, n);
    printf("\n");

    // 13.2
    multiply_upper_triangle(matrix, n);
    printf("\n");

    // 23.1
    print_spiral(matrix, n);
    printf("\n");

    // 23.2
    print_max_row_sum(matrix, n);

    return 0;
}
