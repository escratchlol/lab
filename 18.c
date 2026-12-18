#include <stdio.h>
#include <locale.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <string.h>

struct point {
    double x;
    double y;
    char name;
};

typedef struct {
    int day;
    int month;
    int year;
} Date;

typedef struct {
    char brand[50];
    char maker[50];
    float capacity;
    int year;
    Date date;
} Truck;

#define Count 2
typedef struct point Point;

void put_point(Point z);
float dist(Point z, Point w);
Point midpoint(Point z, Point w);
int quarter(Point z);
void print_window(const char* text);

int main() {
    setlocale(LC_ALL, "Russian");

    puts("задание 1");
    Point a, b;
    printf("Введите координаты точки A (x y): ");
    if (scanf("%lf %lf", &a.x, &a.y) != 2) {
        puts("Ошибка ввода");
        return 1;
    }
    a.name = 'A';
    printf("Введите координаты точки B (x y): ");
    if (scanf("%lf %lf", &b.x, &b.y) != 2) {
        puts("Ошибка ввода");
        return 1;
    }
    b.name = 'B';

    put_point(a);
    put_point(b);

    float distance = dist(a, b);
    printf("Расстояние между точками %c и %c: %.2f\n", a.name, b.name, distance);

    Point m = midpoint(a, b);
    put_point(m);

    int quarter_a = quarter(a);
    if (quarter_a != 0) {
        printf("Точка %c находится в %d четверти\n", a.name, quarter_a);
    }
    else {
        printf("Точка %c находится на оси координат\n", a.name);
    }

    puts("задание 2");

    const char* moths[12] = {
        "Январь", "Февраль", "Март", "Апрель", "Май", "Июнь",
        "Июль", "Август", "Сентябрь", "Октябрь", "Ноябрь", "Декабрь"
    };
    time_t t = time(NULL);
    struct tm* mytime = localtime(&t);

    char buf[128];
    snprintf(buf, sizeof(buf), "Сегодня: %02d %s %04d, время %02d:%02d:%02d",
             mytime->tm_mday, moths[mytime->tm_mon], mytime->tm_year + 1900,
             mytime->tm_hour, mytime->tm_min, mytime->tm_sec);
    print_window(buf);

    puts("задание 3");
    Truck trucks[Count];
    for (int i = 0; i < Count; i++) {
        printf("Введите данные для грузовика %d:\n", i + 1);
        printf("Марка: ");
        scanf("%s", trucks[i].brand);
        printf("Производитель: ");
        scanf("%s", trucks[i].maker);
        printf("Грузоподъемность (тонн): ");
        scanf("%f", &trucks[i].capacity);
        printf("Год выпуска: ");
        scanf("%d", &trucks[i].year);
        printf("Дата регистрации (дд мм гггг): ");
        scanf("%d %d %d", &trucks[i].date.day, &trucks[i].date.month, &trucks[i].date.year);
    }

    time_t now = time(NULL);
    struct tm* cur = localtime(&now);

    for (int i = 0; i < Count; i++) {
        if (trucks[i].capacity <= 3.0) continue;

        struct tm reg = { 0 };
        reg.tm_mday = trucks[i].date.day;
        reg.tm_mon = trucks[i].date.month - 1;
        reg.tm_year = trucks[i].date.year - 1900;
        reg.tm_isdst = -1;
        time_t reg_time = mktime(&reg);

        struct tm year_ago = *cur;
        year_ago.tm_year -= 1;
        year_ago.tm_isdst = -1;
        time_t year_ago_time = mktime(&year_ago);

        if (reg_time < year_ago_time) {
            printf("\nГрузовик %d:\n", i + 1);
            printf("Марка: %s\n", trucks[i].brand);
            printf("Производитель: %s\n", trucks[i].maker);
            printf("Грузоподъемность: %.2f тонн\n", trucks[i].capacity);
            printf("Год выпуска: %d\n", trucks[i].year);
            printf("Дата регистрации: %02d.%02d.%04d\n",
                trucks[i].date.day, trucks[i].date.month, trucks[i].date.year);
        }
    }

    return 0;
}

void put_point(Point z) {
    printf("point %c (%.1f, %.1f)\n", z.name, z.x, z.y);
}

float dist(Point z, Point w) {
    return sqrt(pow(z.x - w.x, 2) + pow(z.y - w.y, 2));
}

Point midpoint(Point z, Point w) {
    Point mid;
    mid.x = (z.x + w.x) / 2;
    mid.y = (z.y + w.y) / 2;
    mid.name = 'M';
    return mid;
}

int quarter(Point z) {
    if (z.x > 0 && z.y > 0) return 1;
    else if (z.x < 0 && z.y > 0) return 2;
    else if (z.x < 0 && z.y < 0) return 3;
    else if (z.x > 0 && z.y < 0) return 4;
    else return 0;
}

void print_window(const char* text) {
    const int W = 80;
    const int H = 10;

    for (int c = 0; c < W; c++) putchar('*');
    putchar('\n');

    for (int r = 0; r < H - 2; r++) {
        putchar('*');
        if (r == (H - 2) / 2) {
            int len = (int)strlen(text);
            int left = (W - 2 - len) / 2;
            int right = W - 2 - len - left;
            if (left < 0) left = 0;
            if (right < 0) right = 0;
            for (int i = 0; i < left; i++) putchar(' ');
            fputs(text, stdout);
            for (int i = 0; i < right; i++) putchar(' ');
        } else {
            for (int i = 0; i < W - 2; i++) putchar(' ');
        }
        putchar('*');
        putchar('\n');
    }

    for (int c = 0; c < W; c++) putchar('*');
    putchar('\n');
}
