#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>

#define MAX_N 100
#define K 10
#define R 40

int seedOnce(void);
int rand10(int mmax);
int rand_range(int a, int b);
double rand_double(double dmin, double dmax);
int* rand10_arr(int n, int mmax);
int* rand_range_arr(int n, int a, int b);
double* rand_double_arr(int n, double dm);
void print_histogram(const int* counter, int k, int r);
double* sort_by_int_part(double* begin, double* end);

int main(void) {
    setlocale(LC_ALL, "Russian");
    seedOnce();

    puts("Задание 1: угадай число");
    int m = 1 + rand() % 10;
    int k;
    printf("Угадайте число от 1 до 10: ");
    if (scanf("%d", &k) != 1) { puts("Ошибка ввода"); return 1; }
    puts(k == m ? "Вы угадали" : "Вы не угадали");

    puts("Задание 1.4: Камень(0) Ножницы(1) Бумага(2)");
    const char* names[3] = { "Камень", "Ножницы", "Бумага" };
    int again = 1;
    while (again) {
        int user_choice;
        if (scanf("%d", &user_choice) != 1 || user_choice < 0 || user_choice > 2) {
            puts("Ошибка ввода"); return 1;
        }
        int computer_choice = rand() % 3;
        printf("Вы выбрали: %s\n", names[user_choice]);
        printf("Компьютер выбрал: %s\n", names[computer_choice]);
        if (user_choice == computer_choice) puts("Ничья!");
        else if ((user_choice == 0 && computer_choice == 1) ||
                 (user_choice == 1 && computer_choice == 2) ||
                 (user_choice == 2 && computer_choice == 0)) puts("Вы выиграли!");
        else puts("Компьютер выиграл!");
        puts("Хотите сыграть еще раз? (1 - да, 0 - нет)");
        if (scanf("%d", &again) != 1 || (again != 0 && again != 1)) {
            puts("Ошибка ввода"); return 1;
        }
    }

    puts("Задание 2: генераторы случайных чисел");
    int nmax;
    printf("Введите максимальное число nmax: ");
    if (scanf("%d", &nmax) != 1 || nmax <= 0) { puts("Ошибка ввода"); return 1; }

    double dmin, dmax;
    printf("Введите минимальное и максимальное число в диапазоне: ");
    if (scanf("%lf %lf", &dmin, &dmax) != 2 || dmin >= dmax) {
        puts("Ошибка ввода"); return 1;
    }

    double dm;
    printf("Введите число для диапазона (dm > 0): ");
    if (scanf("%lf", &dm) != 1 || dm <= 0) { puts("Ошибка ввода"); return 1; }

    printf("Случайное целое от 1 до %d: %d\n", nmax, rand10(nmax));
    printf("Случайное вещественное от %.2f до %.2f: %.2f\n",
           dmin, dmax, rand_double(dmin, dmax));

    int n;
    printf("Введите количество элементов массивов (n, не более %d): ", MAX_N);
    if (scanf("%d", &n) != 1 || n <= 0) { puts("Ошибка ввода"); return 1; }
    if (n > MAX_N) {
        printf("n = %d превышает ёмкость буфера, обрезаем до %d\n", n, MAX_N);
        n = MAX_N;
    }

    printf("rand10_arr(%d, %d)\n", n, nmax);
    int* ai = rand10_arr(n, nmax);
    for (int i = 0; i < n; i++) printf("%d ", ai[i]);
    printf("\n");

    printf("rand_double_arr(%d, %.2f)\n", n, dm);
    double* ad = rand_double_arr(n, dm);
    for (int i = 0; i < n; i++) printf("%.3f ", ad[i]);
    printf("\n");

    puts("Задание 3: гистограмма частот (диапазон 1..K)");
    int counter[K] = { 0 };
    int* arr = rand10_arr(n, K);
    for (int i = 0; i < n; i++) {
        if (arr[i] >= 1 && arr[i] <= K)
            counter[arr[i] - 1]++;
    }
    print_histogram(counter, K, R);

    puts("Задание 3 (п.5*): гистограмма на произвольном интервале");
    int a, b;
    printf("Введите интервал [a, b] (1 <= a <= b): ");
    if (scanf("%d %d", &a, &b) != 2 || a < 1 || b < a) {
        puts("Ошибка ввода"); return 1;
    }
    int K2 = b - a + 1;
    int* counter2 = calloc((size_t)K2, sizeof(int));
    if (!counter2) { puts("Нет памяти"); return 1; }
    int* arr2 = rand_range_arr(n, a, b);
    for (int i = 0; i < n; i++) {
        if (arr2[i] >= a && arr2[i] <= b)
            counter2[arr2[i] - a]++;
    }
    printf("Значения (a=%d, b=%d, K=%d):\n", a, b, K2);
    print_histogram(counter2, K2, R);
    free(counter2);

    puts("Упорядочивание по убыванию целой части (доп. задание)");
    sort_by_int_part(ad, ad + n);
    for (int i = 0; i < n; i++) printf("%.3f ", ad[i]);
    printf("\n");

    return 0;
}

int seedOnce(void) {
    static int seeded = 0;
    if (!seeded) { srand((unsigned int)time(NULL)); seeded = 1; }
    return seeded;
}

int rand10(int mmax) {
    seedOnce();
    if (mmax <= 1) return 1;
    return 1 + rand() % mmax;
}

int rand_range(int a, int b) {
    seedOnce();
    if (b <= a) return a;
    return a + rand() % (b - a + 1);
}

double rand_double(double dmin, double dmax) {
    seedOnce();
    return dmin + (double)rand() / ((double)RAND_MAX / (dmax - dmin));
}

int* rand10_arr(int n, int mmax) {
    static int buf[MAX_N];
    if (n > MAX_N) n = MAX_N;
    for (int i = 0; i < n; i++) buf[i] = rand10(mmax);
    return buf;
}

int* rand_range_arr(int n, int a, int b) {
    static int buf[MAX_N];
    if (n > MAX_N) n = MAX_N;
    for (int i = 0; i < n; i++) buf[i] = rand_range(a, b);
    return buf;
}

double* rand_double_arr(int n, double dm) {
    static double buf[MAX_N];
    if (n > MAX_N) n = MAX_N;
    for (int i = 0; i < n; i++) buf[i] = rand_double(-dm, dm);
    return buf;
}

void print_histogram(const int* counter, int k, int r) {
    int cmax = 0;
    for (int i = 0; i < k; i++)
        if (counter[i] > cmax) cmax = counter[i];
    if (cmax == 0) { puts("(все счётчики нулевые)"); return; }

    for (int row = r; row >= 1; row--) {
        for (int i = 0; i < k; i++) {
            int x = (int)((double)counter[i] / cmax * r);
            putchar(x >= row ? '*' : ' ');
            putchar(' ');
        }
        putchar('\n');
    }
    for (int i = 0; i < k; i++) printf("%-2d", i + 1);
    putchar('\n');
    for (int i = 0; i < k; i++) printf("%-2d", counter[i]);
    putchar('\n');
}

double* sort_by_int_part(double* begin, double* end) {
    for (double* i = begin; i < end - 1; i++) {
        for (double* j = i + 1; j < end; j++) {
            if ((int)(*i) < (int)(*j)) {
                double temp = *i;
                *i = *j;
                *j = temp;
            }
        }
    }
    return begin;
}
