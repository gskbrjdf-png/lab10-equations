#ifndef IO_H
#define IO_H

#include "methods.h"

// Печать красивой таблицы результатов в консоль
void print_results_table(Equation eq, double a, double b, 
                         Result res_bisect, Result res_chords, Result res_newton);

// Рисование графика функции символами
void draw_graph(Equation eq, double a, double b);

// Сохранение отчета в файл
void save_report(const char *filename, Equation eq, double a, double b, 
                 Result res_bisect, Result res_chords, Result res_newton);

#endif 
