# Домашнее задание к работе 12

## Условие задачи
Реализовать функцию `calculate(TFun prtf, double *x, int n)`, которая по заданной указателем `prtf` функции для значений массива `x` размера `n` определяет аргумент максимального значения функции.

## 1. Алгоритм и блок-схема

### Алгоритм
**Часть 1: Основная программа (main)
1. **Начало**.
2. Установить локаль для корректного отображения кириллицы: `setlocale(LC_ALL, "Ru")`.
3. Ввести количество точек `n` (проверить корректность: `n > 0`).
4. Выделить память под массив `arr_x` из `n` элементов типа `double`.
5. Заполнить массив с клавиатуры: для `i` от `0` до `n-1` запросить `arr_x[i]`.
6. Вывести меню выбора функции (1 — `funY`, 2 — `funV`, 3 — `funS`).
7. Ввести номер функции `choice`.
8. Получить указатель на функцию через `chooseFunction(choice)`.
9. Если выбор неверный — вывести сообщение, освободить память, завершить.
10. Вызвать `calculate(selectedFunction, arr_x, n)` для поиска аргумента максимального значения функции.
11. Вывести результат.
12. Освободить память.
13. **Конец**.

**Часть 2: Функция выбора функции (chooseFunction)
1. **Начало функции**: получение номера `choice`.
2. `switch (choice)`:
     - `1` → вернуть `funY`;
     - `2` → вернуть `funV`;
     - `3` → вернуть `funS`;
     - иначе → вернуть `NULL`.
3. **Конец**.

**Часть 3: Функция вычисления аргумента максимума (calculate)
1. **Начало функции**: получение указателя на функцию `ptrf`, массива `x`, размера `n`.
2. Присвоить `imax = 0`.
3. Цикл по `i` от `0` до `n-1`:
     - если `ptrf(x[i]) > ptrf(x[imax])`, то `imax = i`.
4. Вернуть `x[imax]` — аргумент максимального значения функции.
5. **Конец**.

**Часть 4: Функции funY, funV, funS
1. `funY(x) = log(|sqrt(x³)|)`
2. `funV(x)` — кусочно-заданная:
     - `sqrt(tg(x² − 1))`, если `x > 1`;
     - `−2x`, если `0 ≤ x ≤ 1`;
     - `exp(cos(x))`, если `x < 0`.
3. `funS(x) = (x−1)/(x+1) + (1/3)((x−1)/(x+1))³ + (1/5)((x−1)/(x+1))⁵ + (1/7)((x−1)/(x+1))⁷`
   
### Блок-схема

<img width="992" height="1062" alt="lab22" src="https://github.com/user-attachments/assets/78cb25a5-b7c7-4bf7-86a4-09b1e9e1a790" />

## 2. Реализация программы

```c
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <locale.h>
typedef double(*TFun)(double);
TFun chooseFunction(int choice);
double funS(double x);
double funY(double x);
double funV(double x);
double calculate(TFun ptrf, double* x, int n);
int main()
{
	setlocale(LC_ALL, "Russian");
	puts("Задание 3");
	int choice;
	double x;
	printf("Введите количество точек: ");
	int n;
	if (scanf("%d", &n) != 1 || n <= 0) {
		printf("Неверное n\n");
		return 1;
	}
	printf("Введите %d значений x:\n", n);
	double* arr_x = (double*)malloc(n * sizeof(double));
	if (!arr_x) return 1;
	for (int i = 0; i < n; i++) {
		printf("x[%d]: ", i);
		scanf("%lf", &arr_x[i]);
	}
	printf("Выберите функцию:\n");
	printf("1. y = log(|sqrt(x^3)|)\n");
	printf("2. v = { sqrt(tg(x^2 - 1)), если x > 1\n");
	printf("        -2x, если 0 <= x <= 1\n");
	printf("        exp(cos(x)), если x < 0 }\n");
	printf("3. s = (x - 1)/(x + 1) + (1/3)((x - 1)/(x + 1))^3 + (1/5)((x - 1)/(x + 1))^5 + (1/7)((x - 1)/(x + 1))^7\n");
	scanf("%d", &choice);
	TFun selectedFunction = chooseFunction(choice);
	if (selectedFunction == NULL)
	{
		printf("Неверный выбор.\n");
		free(arr_x);
		return 1;
	}
	x = calculate(selectedFunction, arr_x, n);
	printf("Результат: %lf\n", x);
	free(arr_x);
	return 0;
}
double funY(double x)
{
	return log(fabs(sqrt(pow(x, 3))));
}
double funV(double x)
{
	if (x > 1)
		return sqrt(tan(x * x - 1));
	if (x <= 1 && x >= 0)
		return -2 * x;
	if (x < 0)
		return exp(cos(x));
	return NAN;
}
double funS(double x)
{
	return (x - 1) / (x + 1)
		+ (1.0 / 3.0) * pow((x - 1) / (x + 1), 3)
		+ (1.0 / 5.0) * pow((x - 1) / (x + 1), 5)
		+ (1.0 / 7.0) * pow((x - 1) / (x + 1), 7);
}
TFun chooseFunction(int choice)
{
	switch (choice)
	{
	case 1:
		return funY;
	case 2:
		return funV;
	case 3:
		return funS;
	default:
		return NULL;
	}
}
double calculate(TFun ptrf, double* x, int n) {
	int i = 0;
	int imax = 0;
	for (i = 0; i < n; i++) {
		if (ptrf(x[i]) > ptrf(x[imax])) {
			imax = i;
		}
	}
	return x[imax];
}
```

## 3. Результаты работы программы

```
Задание 3
Введите количество точек: 4
Введите 4 значений x:
x[0]: 2
x[1]: 1
x[2]: 3
x[3]: 5
Выберите функцию:
1. y = log(|sqrt(x^3)|)
2. v = { sqrt(tg(x^2 - 1)), если x > 1
        -2x, если 0 <= x <= 1
        exp(cos(x)), если x < 0 }
3. s = (x - 1)/(x + 1) + (1/3)((x - 1)/(x + 1))^3 + (1/5)((x - 1)/(x + 1))^5 + (1/7)((x - 1)/(x + 1))^7
2
Результат: 2,000000
```

## 4. Информация о разработчике

Лысюк Есения Викторовна бИД - 262 1пг
