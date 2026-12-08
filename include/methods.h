#ifndef METHODS_H
#define METHODS_H

// Структура для описания уравнения
typedef struct {
    int id;
    char name[100];         // Название для вывода (например, "x*x - 2 = 0")
    double (*f)(double);    // Указатель на саму функцию
    double (*df)(double);   // Указатель на производную (нужно для метода касательных)
} Equation;

// Структура для сохранения результата работы метода
typedef struct {
    double root;        // Найденный корень
    int iterations;     // Количество итераций
    int func_calls;     // Сколько раз вызывали функцию
    double time_ms;     // Время выполнения в миллисекундах
    int success;        // 1 - успех, 0 - ошибка (например, не сошлось)
} Result;

// Прототипы методов (Модуль 2 и 3)
Result solve_bisection(Equation eq, double a, double b, double eps);
Result solve_chords(Equation eq, double a, double b, double eps);
Result solve_newton(Equation eq, double a, double b, double eps);

#endif
