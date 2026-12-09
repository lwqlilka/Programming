#include <stdio.h>
#include <stdlib.h>

int** pam(int n) {
    int** matrix = malloc(n * sizeof(int*));
    if (matrix == NULL) {
        printf("Ошибка выделения памяти\n");
        return NULL;
    }
    for (int i = 0; i < n; i++) {
        matrix[i] = malloc(n * sizeof(int));
        if (matrix[i] == NULL) {
            printf("Ошибка выделения памяти\n");
            return NULL;
        }
    }
    return matrix;
}

void freem(int** matrix, int n) {
    for (int i = 0; i < n; i++) {
        free(matrix[i]);
    }
    free(matrix);
}

void printm(int** matrix, int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            printf("%4d ", matrix[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

void zapoln(int** matrix, int n) {
    int k = 1;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            matrix[i][j] = k++;
        }
    }
}

int** pov90(int** m, int n) {
    int** mn = pam(n);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            mn[j][n - 1 - i] = m[i][j];
        }
    }
    return mn;
}

int** trans(int** m, int n) {
    int** mn = pam(n);
    
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            mn[i][j] = m[j][i]; 
        }
    }
   
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n / 2; j++) {
            int l = mn[i][j];
            mn[i][j] = mn[i][n - 1 - j];
            mn[i][n - 1 - j] = l;
        }
    }
    return mn;
}

int sravn(int** a, int** b, int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (a[i][j] != b[i][j]) {
                return 0;
            }
        }
    }
    return 1;
}

int main() {
    int n;
    printf("Введите размер матрицы N: ");
    scanf("%d", &n);

    int** uk = pam(n);
    zapoln(uk, n);

    printf("\nИсходная матрица\n");
    printm(uk, n);

    int vibor;
    do {
        printf("--- МЕНЮ ---\n");
        printf("1. Повернуть на 90 градусов\n");
        printf("2. Повернуть на 180 градусов\n");
        printf("3. Повернуть на 270 градусов\n");
        printf("4. Проверка методом транспонирования и отражения\n");
        printf("0. Выход\n");
        printf("Выбор: ");
        scanf("%d", &vibor);

        if (vibor == 1) {
            int** uknov = pov90(uk, n);
            printf("\nПоворот на 90 градусов:\n");
            printm(uknov, n);
            freem(uknov, n);
            
        } else if (vibor == 2) {
            int** uknov = pov90(uk, n);
            int** uknov2 = pov90(uknov, n);
            printf("\nПоворот на 180 градусов:\n");
            printm(uknov2, n);
            freem(uknov, n);
            freem(uknov2, n);
            
        } else if (vibor == 3) {
            int** uknov = pov90(uk, n);
            int** uknov2 = pov90(uknov, n);
            int** uknov3 = pov90(uknov2, n);
            printf("\nПоворот на 270 градусов:\n");
            printm(uknov3, n);
            freem(uknov, n);
            freem(uknov2, n);
            freem(uknov3, n);
            
        } else if (vibor == 4) {
            printf("\nПроверка другим методом\n");
            int** res1 = pov90(uk, n);
            int** res2 = trans(uk, n);
            
            printf("Матрица (поворотом на 90):\n");
            printm(res1, n);
            
            printf("Матрица (транспонированием и отражением):\n");
            printm(res2, n);
            
            if (sravn(res1, res2, n)) {
                printf("РЕЗУЛЬТАТ: Матрицы СОВПАДАЮТ!\n\n");
            } else {
                printf("РЕЗУЛЬТАТ: ОШИБКА! Матрицы НЕ СОВПАДАЮТ\n\n");
            }
            
            freem(res1, n);
            freem(res2, n);
        }

    } while (vibor != 0);

    freem(uk, n);
    printf("Программа завершена\n");

    return 0;
}