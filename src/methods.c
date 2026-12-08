#include <stdio.h>
#include <math.h>
#include <time.h>
#include "methods.h"

Result solve_bisection(Equation eq, double a, double b, double eps) {
    Result res;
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

    return res;
}