#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <math.h>
#include <time.h>

#define MAX_SIZE 50
#define SIZE_7 7
#define GRADES 11
#define CLASSES 4
#define EPS 1e-6

/* Задание 1 */
void fill_task1_var4(double arr[MAX_SIZE][MAX_SIZE], int rows, int cols);
void print_task1(double arr[MAX_SIZE][MAX_SIZE], int rows, int cols);
void search_task1(double arr[MAX_SIZE][MAX_SIZE], int rows, int cols);

/* Задание 2 */
void fill_random_7x7(int mat[SIZE_7][SIZE_7]);
void print_7x7(int mat[SIZE_7][SIZE_7]);
void transpose_7x7(int src[SIZE_7][SIZE_7], int dst[SIZE_7][SIZE_7]);
void sum_col2_gt10(int mat[SIZE_7][SIZE_7]);
void count_row_neighbors(int mat[SIZE_7][SIZE_7]);
void count_col_neighbors(int mat[SIZE_7][SIZE_7]);
void find_lowest_max(int mat[SIZE_7][SIZE_7]);

/* Задание 3 */
void fill_students(int st[GRADES][CLASSES]);
void print_students(int st[GRADES][CLASSES]);
int find_max_parallel(int st[GRADES][CLASSES], int* max_grade);


int main(void) {

    srand((unsigned int)time(NULL));
    setlocale(LC_ALL, "ru_RU.UTF-8");

    // ЗАДАНИЕ 1
    printf("ЗАДАНИЕ 1\n");
    double arr1[MAX_SIZE][MAX_SIZE];
    int rows, cols;

    printf("Введите количество строк и столбцов (от 2 до %d): ", MAX_SIZE);
    scanf("%d %d", &rows, &cols);

    if (rows < 2 || rows > MAX_SIZE || cols < 2 || cols > MAX_SIZE) {
        printf("Ошибка: размерность должна быть от 2 до %d!\n", MAX_SIZE);
        return 1;
    }

    fill_task1_var4(arr1, rows, cols);
    print_task1(arr1, rows, cols);

    // 1.3 (п.4): элемент в левом верхнем углу массива [0][0]
    printf("\n1.3 Элемент в левом верхнем углу [0][0] = %.2lf\n", arr1[0][0]);

    search_task1(arr1, rows, cols);

    // ЗАДАНИЕ 2 
    printf("\nЗАДАНИЕ 2\n");
    int mat[SIZE_7][SIZE_7], trans[SIZE_7][SIZE_7];

    fill_random_7x7(mat);
    printf("Исходная матрица 7x7:\n");
    print_7x7(mat);

    transpose_7x7(mat, trans);
    printf("\nТранспонированная матрица 7x7:\n");
    print_7x7(trans);

    printf("\n");
    sum_col2_gt10(mat);
    count_row_neighbors(mat);
    count_col_neighbors(mat);
    find_lowest_max(mat);

    // ЗАДАНИЕ 3
    printf("\nЗАДАНИЕ 3\n");
    int students[GRADES][CLASSES];
    fill_students(students);
    print_students(students);

    int best_grade = 1;
    int max_pupils = find_max_parallel(students, &best_grade);
    printf("\nЧисленность самой большой параллели (%d-й): %d учеников.\n", best_grade, max_pupils);

    return 0;
}

/* ОПРЕДЕЛЕНИЯ ФУНКЦИЙ ЗАДАНИЯ 1 */

// 1.1 (Вариант 4): отношение порядкового номера элемента в строке (j + 1) к номеру столбца (j)
void fill_task1_var4(double arr[MAX_SIZE][MAX_SIZE], int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (j == 0) {
                arr[i][j] = 0.0;
            }
            else {
                arr[i][j] = (double)(j + 1) / j;
            }
        }
    }
}

// 1.2: Вывод в виде таблицы с индексами строк и столбцов
void print_task1(double arr[MAX_SIZE][MAX_SIZE], int rows, int cols) {
    printf("\n     ");
    for (int j = 0; j < cols; j++) {
        printf(" [%2d]  ", j);
    }
    printf("\n");

    for (int i = 0; i < rows; i++) {
        printf("[%2d] ", i);
        for (int j = 0; j < cols; j++) {
            printf("%6.2lf ", arr[i][j]);
        }
        printf("\n");
    }
}

// 1.4: Поиск минимума в строке, максимума в столбце и значения на диагонали
void search_task1(double arr[MAX_SIZE][MAX_SIZE], int rows, int cols) {
    int r, c;
    double target;

    // а) минимальный в заданной строке
    printf("\nВведите номер строки для поиска минимума (0..%d): ", rows - 1);
    scanf("%d", &r);
    if (r >= 0 && r < rows) {
        double min_val = arr[r][0];
        for (int j = 1; j < cols; j++) {
            if (arr[r][j] < min_val) min_val = arr[r][j];
        }
        printf("Минимальный элемент в строке %d: %.2lf\n", r, min_val);
    }

    // б) максимальный в указанном столбце
    printf("Введите номер столбца для поиска максимума (0..%d): ", cols - 1);
    scanf("%d", &c);
    if (c >= 0 && c < cols) {
        double max_val = arr[0][c];
        for (int i = 1; i < rows; i++) {
            if (arr[i][c] > max_val) max_val = arr[i][c];
        }
        printf("Максимальный элемент в столбце %d: %.2lf\n", c, max_val);
    }

    // в) заданное значение на главной диагонали
    printf("Введите значение для поиска на главной диагонали: ");
    scanf("%lf", &target);
    int diag_limit = (rows < cols) ? rows : cols;
    int found = 0;
    for (int i = 0; i < diag_limit; i++) {
        if (fabs(arr[i][i] - target) < EPS) {
            printf("Значение %.2lf найдено на диагонали в позиции [%d][%d]\n", target, i, i);
            found = 1;
        }
    }
    if (!found) {
        printf("Значение %.2lf на главной диагонали не найдено.\n", target);
    }
}

/* ОПРЕДЕЛЕНИЯ ФУНКЦИЙ ЗАДАНИЯ 2 */

void fill_random_7x7(int mat[SIZE_7][SIZE_7]) {
    for (int i = 0; i < SIZE_7; i++) {
        for (int j = 0; j < SIZE_7; j++) {
            // Случайное число от -10 до 10
            mat[i][j] = rand() % 21 - 10;
        }
    }
}

void print_7x7(int mat[SIZE_7][SIZE_7]) {
    for (int i = 0; i < SIZE_7; i++) {
        for (int j = 0; j < SIZE_7; j++) {
            printf("%4d ", mat[i][j]);
        }
        printf("\n");
    }
}

// 2.1: Транспонирование
void transpose_7x7(int src[SIZE_7][SIZE_7], int dst[SIZE_7][SIZE_7]) {
    for (int i = 0; i < SIZE_7; i++) {
        for (int j = 0; j < SIZE_7; j++) {
            dst[j][i] = src[i][j];
        }
    }
}

// 2.2 (Пункт 1): сумма элементов второго столбца (индекс 1), больших 10
void sum_col2_gt10(int mat[SIZE_7][SIZE_7]) {
    int sum = 0;
    int col_idx = 1; // Второй столбец по счету имеет индекс 1
    for (int i = 0; i < SIZE_7; i++) {
        if (mat[i][col_idx] > 10) {
            sum += mat[i][col_idx];
        }
    }
    printf("2.2 (п.1) Сумма элементов 2-го столбца, больших 10: %d\n", sum);
}

// 2.3 (Пункт 1): Подсчет пар одинаковых соседних элементов в одной строке
void count_row_neighbors(int mat[SIZE_7][SIZE_7]) {
    int row_pairs = 0;
    for (int i = 0; i < SIZE_7; i++) {
        for (int j = 0; j + 1 < SIZE_7; j++) {
            if (mat[i][j] == mat[i][j + 1]) {
                row_pairs++;
            }
        }
    }
    printf("2.3 (п.1) Число пар одинаковых соседних элементов в строках: %d\n", row_pairs);
}

// 2.3 (Пункт 2): Подсчет пар одинаковых соседних элементов в одном столбце
void count_col_neighbors(int mat[SIZE_7][SIZE_7]) {
    int col_pairs = 0;
    for (int i = 0; i + 1 < SIZE_7; i++) {
        for (int j = 0; j < SIZE_7; j++) {
            if (mat[i][j] == mat[i + 1][j]) {
                col_pairs++;
            }
        }
    }
    printf("2.3 (п.2) Число пар одинаковых соседних элементов в столбцах: %d\n", col_pairs);
}

// 2.4: Координаты самого нижнего максимального элемента
void find_lowest_max(int mat[SIZE_7][SIZE_7]) {
    int max_val = mat[0][0];
    int max_r = 0, max_c = 0;

    for (int i = 0; i < SIZE_7; i++) {
        for (int j = 0; j < SIZE_7; j++) {
            if (mat[i][j] >= max_val) {
                max_val = mat[i][j];
                max_r = i;
                max_c = j;
            }
        }
    }
    printf("2.4 Максимальный элемент = %d, координаты самого нижнего: [%d][%d]\n", max_val, max_r, max_c);
}

/* ОПРЕДЕЛЕНИЯ ФУНКЦИЙ ЗАДАНИЯ 3 */

void fill_students(int st[GRADES][CLASSES]) {
    for (int i = 0; i < GRADES; i++) {
        for (int j = 0; j < CLASSES; j++) {
            // Случайное количество учеников в классе от 20 до 32
            st[i][j] = 20 + rand() % 13;
        }
    }
}

void print_students(int st[GRADES][CLASSES]) {
    printf("Параллель | Кл.1 | Кл.2 | Кл.3 | Кл.4\n");
    for (int i = 0; i < GRADES; i++) {
        printf("   %2d-я   |", i + 1);
        for (int j = 0; j < CLASSES; j++) {
            printf("  %2d  |", st[i][j]);
        }
        printf("\n");
    }
}

int find_max_parallel(int st[GRADES][CLASSES], int* max_grade) {
    int max_sum = 0;
    *max_grade = 1;

    for (int i = 0; i < GRADES; i++) {
        int row_sum = 0;
        for (int j = 0; j < CLASSES; j++) {
            row_sum += st[i][j];
        }
        if (row_sum > max_sum) {
            max_sum = row_sum;
            *max_grade = i + 1;
        }
    }
    return max_sum;
}
