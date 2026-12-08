#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#include "methods.h"

// Сами математические функции
double func_x2_minus_2(double x);
double deriv_x2_minus_2(double x);

double func_sin_minus_05(double x);
double deriv_sin_minus_05(double x);

// Функция для чтения уравнений из файла func.txt
// Возвращает количество успешно прочитанных уравнений
int load_equations(const char *filename, Equation *eqs, int max_eqs);

// Функция проверки, что на концах отрезка разные знаки
int check_interval(Equation eq, double a, double b);

#endif 
