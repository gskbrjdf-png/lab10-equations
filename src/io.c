#include <stdio.h>
#include "io.h"
#include "methods.h"
#include "functions.h"
#include <stdlib.h>

void print_results_table(Equation eq, double a, double b, Result r1, Result r2, Result r3) {
    printf("\n--- Результаты для отрезка [%.2f, %.2f] ---\n", a, b);
    printf("+---------------------+------------+------------+------------+\n");
    printf("| Метод               | Корень (x) | Итерации   | Время (мс) |\n");
    printf("+---------------------+------------+------------+------------+\n");
    printf("| Бисекция            | %-10.6f | %-10d | %-10.4f |\n", r1.root, r1.iterations, r1.time_ms);
    printf("| Хорды               | %-10.6f | %-10d | %-10.4f |\n", r2.root, r2.iterations, r2.time_ms);
    printf("| Ньютон              | %-10.6f | %-10d | %-10.4f |\n", r3.root, r3.iterations, r3.time_ms);
    printf("+---------------------+------------+------------+------------+\n");
}

void draw_graph(Equation eq, double a, double b) {
    printf("\nГрафик функции на отрезке [%.2f, %.2f]:\n", a, b);
    int width = 40;
    double step = (b - a) / width;
    
    for (int i = 0; i <= width; i++) {
        double x = a + i * step;
        double y = eq.f(x);
        
        printf("%6.2f | ", x);
        int stars = (int)(y * 5); 
        if (stars < 0) stars = 0;
        if (stars > 50) stars = 50;
        
        for (int j = 0; j < stars; j++) printf("*");
        printf("\n");
    }
}

void save_report(const char* filename, Equation eq, double a, double b, Result r1, Result r2, Result r3) {
    FILE* f = fopen(filename, "a");
    if (!f) return;
    
    fprintf(f, "--- Отчет для уравнения на отрезке [%.2f, %.2f] ---\n", a, b);
    fprintf(f, "Метод бисекции: корень = %.6f, итераций = %d, время = %.4f мс\n", r1.root, r1.iterations, r1.time_ms);
    fprintf(f, "Метод хорд:     корень = %.6f, итераций = %d, время = %.4f мс\n", r2.root, r2.iterations, r2.time_ms);
    fprintf(f, "Метод Ньютона:  корень = %.6f, итераций = %d, время = %.4f мс\n\n", r3.root, r3.iterations, r3.time_ms);
    
    fclose(f);
}
