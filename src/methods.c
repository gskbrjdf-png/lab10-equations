#include <stdio.h>
#include <math.h>
#include <time.h>
#include "methods.h"

Result solve_bisection(Equation eq, double a, double b, double eps) {
    Result res;
 feature/module3
    clock_t start = clock();
    int iterations = 0;
    double c = (a + b) / 2.0;

    if (eq.f(a) * eq.f(b) >= 0) {
        res.root = 0; 
        res.iterations = 0; 
        res.time_ms = 0;
        return res;
    }

    while ((b - a) >= eps) {
        c = (a + b) / 2.0;
        if (fabs(eq.f(c)) < eps) break;
        if (eq.f(a) * eq.f(c) < 0) {
            b = c;
        } else {
            a = c;
        }
        iterations++;
    }

    clock_t end = clock();
    res.root = c;
    res.iterations = iterations;
    res.time_ms = (double)(end - start) / CLOCKS_PER_SEC * 1000.0; // Переводим в миллисекунды
    
    return res;
}

Result solve_chords(Equation eq, double a, double b, double eps) {
    Result res;
    clock_t start = clock();
    int iterations = 0;
    double x = a;

    if (eq.f(a) * eq.f(b) >= 0) {
        res.root = 0; 
        res.iterations = 0; 
        res.time_ms = 0;
        return res;
    }

    do {
        x = a - eq.f(a) * (b - a) / (eq.f(b) - eq.f(a));
        if (eq.f(a) * eq.f(x) < 0) {
            b = x;
        } else {
            a = x;
        }
        iterations++;
    } while (fabs(eq.f(x)) > eps && iterations < 1000);

    clock_t end = clock();
    res.root = x;
    res.iterations = iterations;
    res.time_ms = (double)(end - start) / CLOCKS_PER_SEC * 1000.0;
    return res;
}

Result solve_newton(Equation eq, double a, double b, double eps) {
    Result res;
    clock_t start = clock();
    int iterations = 0;
    double x = (a + b) / 2.0;
    double next_x;

    do {
        double f_val = eq.f(x);
        double d_val = eq.df(x); // Тут используем df вместо deriv
        
        if (fabs(d_val) < 1e-12) break;

        next_x = x - f_val / d_val;
        
        if (fabs(next_x - x) < eps) {
            x = next_x;
            iterations++;
            break;
        }
        x = next_x;
        iterations++;
    } while (iterations < 1000);

    clock_t end = clock();
    res.root = x;
    res.iterations = iterations;
    res.time_ms = (double)(end - start) / CLOCKS_PER_SEC * 1000.0;
=======
    res.success = 0;
    res.func_calls = 0;
    res.iterations = 0;

    double fa = eq.f(a);
    double fb = eq.f(b);
    res.func_calls += 2;

    if (fa * fb >= 0) {
        return res;
    }

    clock_t start = clock();
    double mid;

    while ((b - a) / 2.0 > eps) {
        mid = (a + b) / 2.0;
        double fmid = eq.f(mid);
        res.func_calls++;

        if (fabs(fmid) < eps) {
            res.root = mid;
            res.success = 1;
            break;
        }

        if (fa * fmid < 0) {
            b = mid;
            fb = fmid;
        } else {
            a = mid;
            fa = fmid;
        }

        res.iterations++;
    }

    clock_t end = clock();
    res.time_ms = ((double)(end - start) / CLOCKS_PER_SEC) * 1000.0;

    if (!res.success) {
        res.root = (a + b) / 2.0;
        res.success = 1;
    }

 main
    return res;
}