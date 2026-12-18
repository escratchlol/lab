#include <stdio.h>
#include <locale.h>
#include <math.h>

#define N 10

unsigned char get_byte(const void* x6, int i);
int size_int();
int size_of_char(void);
int size_of_short(void);
int size_of_int(void);
int size_of_long(void);
int size_of_long_long(void);
int size_of_float(void);
int size_of_double(void);
int size_of_long_double(void);
int size_of_pointer(void);

int main()
{
    setlocale(LC_ALL, "Ru");

    puts("задание 1");
    printf("указатель на char: %lu \n", sizeof(char*));
    printf("указатель на int: %lu \n", sizeof(int*));
    printf("указатель на double: %lu \n", sizeof(double*));

    puts("задание 2");
    float PI = 3.14159, * p1, * p2;
    p1 = p2 = &PI;
    printf("По адресу p1=%p хранится *p1=%g\n", (void*)p1, *p1);
    printf("По адресу p2=%p хранится *p2=%g\n", (void*)p2, *p2);

    puts("задание 3");
    int* pа, x = 5;
    pа = &x;
    printf("По адресу %p хранится *ptr=%d\n", (void*)pа, *pа);
    printf("После pа++ адрес %p (разыменование не выполняется)\n", (void*)(pа + 1));
    printf("После pа-- адрес %p, *ptr=%d\n", (void*)pа, *pа);

    puts("3.1");
    double* pа1, x1 = 5;
    pа1 = &x1;
    printf("По адресу %p хранится *ptr=%g\n", (void*)pа1, *pа1);
    printf("После pа1++ адрес %p (разыменование не выполняется)\n", (void*)(pа1 + 1));
    printf("После pа1-- адрес %p, *ptr=%g\n", (void*)pа1, *pа1);

    puts("char");
    char* pа2, x2 = 5;
    pа2 = &x2;
    printf("По адресу %p хранится *ptr=%d\n", (void*)pа2, *pа2);
    printf("После pа2++ адрес %p (разыменование не выполняется)\n", (void*)(pа2 + 1));
    printf("После pа2-- адрес %p, *ptr=%d\n", (void*)pа2, *pа2);

    puts("long double");
    long double* pа3, x3 = 5;
    pа3 = &x3;
    printf("По адресу %p хранится *ptr=%Lf\n", (void*)pа3, *pа3);
    printf("После pа3++ адрес %p (разыменование не выполняется)\n", (void*)(pа3 + 1));
    printf("После pа3-- адрес %p, *ptr=%Lf\n", (void*)pа3, *pа3);

    puts("short unsigned int");
    short unsigned int* pа4, x4 = 5;
    pа4 = &x4;
    printf("По адресу %p хранится *ptr=%hu\n", (void*)pа4, *pа4);
    printf("После pа4++ адрес %p (разыменование не выполняется)\n", (void*)(pа4 + 1));
    printf("После pа4-- адрес %p, *ptr=%hu\n", (void*)pа4, *pа4);

    puts("_Bool");
    _Bool* pа5, x5 = 5;
    pа5 = &x5;
    printf("По адресу %p хранится *ptr=%d\n", (void*)pа5, *pа5);
    printf("После pа5++ адрес %p (разыменование не выполняется)\n", (void*)(pа5 + 1));
    printf("После pа5-- адрес %p, *ptr=%d\n", (void*)pа5, *pа5);

    puts("задание 4");
    float array[N] = { 1.1, 2.2, 3.3, 4.4, 5.5, 6.6, 7.7, 8.8, 9.9, 10.10 };
    float* ptr_a;
    puts("4.1");
    printf("array =  %p\n", (void*)array);
    printf("&array[0] =  %p\n", (void*)&array[0]);
    printf("&array =  %p\n", (void*)&array);
    puts("4.2");
    ptr_a = array;
    printf("начало %p    ptr_a =  %g\n", (void*)ptr_a, *ptr_a);
    ptr_a++;
    printf("ptr_a++ %p    ptr_a =  %g\n", (void*)ptr_a, *ptr_a);
    ptr_a += 4;
    printf("ptr_a+4 %p    ptr_a =  %g\n", (void*)ptr_a, *ptr_a);
    ptr_a -= 2;
    printf("ptr_a-2 %p    ptr_a =  %g\n", (void*)ptr_a, *ptr_a);
    puts("4.3");
    for (ptr_a = array; ptr_a < array + 10; ptr_a += 2)
    {
        printf("ptr_a =  %p    *ptr_a =  %g\n", (void*)ptr_a, *ptr_a);
    }
    puts("4.4");
    for (ptr_a = array + N - 1; ptr_a >= array; ptr_a--)
    {
        printf("ptr_a =  %p    *ptr_a =  %g\n", (void*)ptr_a, *ptr_a);
    }

    puts("задание 5");

    int x6 = 0x12345678;
    int* prt;
    unsigned char* a1, * a2, * a3, * a4;
    unsigned char* a;

    prt = &x6;
    a = (unsigned char*)prt;

    a1 = a + 3;
    a2 = a + 2;
    a3 = a + 1;
    a4 = a;

    printf("%.2x %.2x %.2x %.2x\n", *a1, *a2, *a3, *a4);
    puts("5.1");
    for (int i = 0; i < (int)sizeof(x6); i++)
    {
        printf("Байт по смещению %d: %02X\n", i, get_byte(&x6, i));
    }

    puts("5.2");
    int     i_val = 12345;
    float   f_val = 12345.0f;
    double  d_val = 12345.0;

    printf("\nint (4 байта):\n");
    for (int i = 0; i < (int)sizeof(i_val); i++) {
        printf("%02X ", get_byte(&i_val, i));
    }
    printf("\n");

    printf("\nfloat (4 байта):\n");
    for (int i = 0; i < (int)sizeof(f_val); i++) {
        printf("%02X ", get_byte(&f_val, i));
    }
    printf("\n");

    printf("\ndouble (8 байт):\n");
    for (int i = 0; i < (int)sizeof(d_val); i++) {
        printf("%02X ", get_byte(&d_val, i));
    }
    printf("\n");

    puts("дз");
    printf("Размер char:        %d байт\n", size_of_char());
    printf("Размер short:       %d байт\n", size_of_short());
    printf("Размер int:         %d байт\n", size_of_int());
    printf("Размер long:        %d байт\n", size_of_long());
    printf("Размер long long:   %d байт\n", size_of_long_long());
    printf("Размер float:       %d байт\n", size_of_float());
    printf("Размер double:      %d байт\n", size_of_double());
    printf("Размер long double: %d байт\n", size_of_long_double());
    printf("Размер указателя:   %d байт\n", size_of_pointer());

    return 0;
}

unsigned char get_byte(const void* x6, int i)
{
    return ((unsigned char*)x6)[i];
}

int size_int() {
    int arr[2];
    return (int)((char*)(&arr[1]) - (char*)(&arr[0]));
}

int size_of_char(void) {
    char a[2];
    return (int)((char*)(&a[1]) - (char*)(&a[0]));
}

int size_of_short(void) {
    short a[2];
    return (int)((char*)(&a[1]) - (char*)(&a[0]));
}

int size_of_int(void) {
    int a[2];
    return (int)((char*)(&a[1]) - (char*)(&a[0]));
}

int size_of_long(void) {
    long a[2];
    return (int)((char*)(&a[1]) - (char*)(&a[0]));
}

int size_of_long_long(void) {
    long long a[2];
    return (int)((char*)(&a[1]) - (char*)(&a[0]));
}

int size_of_float(void) {
    float a[2];
    return (int)((char*)(&a[1]) - (char*)(&a[0]));
}

int size_of_double(void) {
    double a[2];
    return (int)((char*)(&a[1]) - (char*)(&a[0]));
}

int size_of_long_double(void) {
    long double a[2];
    return (int)((char*)(&a[1]) - (char*)(&a[0]));
}

int size_of_pointer(void) {
    void* a[2];
    return (int)((char*)(&a[1]) - (char*)(&a[0]));
}
