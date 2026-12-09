#include <stdio.h>
#include <math.h>
#include <time.h>
#include "methods.h"

Result solve_bisection(Equation eq, double a, double b, double eps) {
    Result res;
    res.success = 0;
    res.func_calls = 0;
    res.iterations = 0;
    res.root = 0;
    res.time_ms = 0;

    double fa = eq.f(a);
    double fb = eq.f(b);
    res.func_calls += 2;

    if (fa * fb >= 0) {
        return res;
    }

    clock_t start = clock();
    double mid = 0;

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
    
    if (!res.success) {
        res.root = (a + b) / 2.0;
        res.success = 1;
    }

    clock_t end = clock();
    res.time_ms = ((double)(end - start) / CLOCKS_PER_SEC) * 1000.0;
    return res;
}

Result solve_chords(Equation eq, double a, double b, double eps) {
    Result res;
    res.success = 0;
    res.func_calls = 0;
    res.iterations = 0;
    res.root = 0;
    res.time_ms = 0;

    if (eq.f(a) * eq.f(b) >= 0) {
        return res;
    }

    clock_t start = clock();
    double x = a;

    do {
        x = a - eq.f(a) * (b - a) / (eq.f(b) - eq.f(a));
        if (eq.f(a) * eq.f(x) < 0) {
            b = x;
        } else {
            a = x;
        }
        res.iterations++;
    } while (fabs(eq.f(x)) > eps && res.iterations < 1000);

    res.root = x;
    res.success = 1;
    clock_t end = clock();
    res.time_ms = ((double)(end - start) / CLOCKS_PER_SEC) * 1000.0;
    return res;
}

Result solve_newton(Equation eq, double a, double b, double eps) {
    Result res;
    res.success = 0;
    res.func_calls = 0;
    res.iterations = 0;
    res.root = 0;
    res.time_ms = 0;

    double x = (a + b) / 2.0;
    clock_t start = clock();

    do {
        double f_val = eq.f(x);
        double d_val = eq.df(x);

        if (fabs(d_val) < 1e-12) break; // Защита от деления на ноль

        double next_x = x - f_val / d_val;
        res.iterations++;

        if (fabs(next_x - x) < eps) {
            x = next_x;
            res.success = 1;
            break;
        }
        x = next_x;
    } while (res.iterations < 1000);

    res.root = x;
    res.success = 1;
    clock_t end = clock();
    res.time_ms = ((double)(end - start) / CLOCKS_PER_SEC) * 1000.0;
    return res;
}