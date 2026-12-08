#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "methods.h"
#include "functions.h"

double func_x2_minus_2(double x) { return x * x - 2.0; }
double deriv_x2_minus_2(double x) { return 2.0 * x; }

double func_sin_minus_05(double x) { return sin(x) - 0.5; }
double deriv_sin_minus_05(double x) { return cos(x); }

int check_interval(Equation eq, double a, double b) {
    if (eq.f(a) * eq.f(b) < 0) {
        return 1;
    }
    return 0;
}

int load_equations(const char *filename, Equation *eqs, int max_count) {
    FILE *file = fopen(filename, "r");
    if (!file) return 0;

    char line[256];
    int count = 0;

    while (fgets(line, sizeof(line), file) && count < max_count) {
        int id;
        char name[100];
        double a, b;

        int parsed = sscanf(line, "%d | %[^|] | %lf | %lf", &id, name, &a, &b);
        
        if (parsed >= 2) {
            eqs[count].id = id;
            
            size_t len = strlen(name);
            while(len > 0 && (name[len-1] == ' ' || name[len-1] == '\n')) {
                name[len-1] = '\0';
                len--;
            }
            strcpy(eqs[count].name, name);

            if (strstr(name, "x*x") != NULL) {
                eqs[count].f = func_x2_minus_2;
                eqs[count].df = deriv_x2_minus_2;
            } else if (strstr(name, "sin") != NULL) {
                eqs[count].f = func_sin_minus_05;
                eqs[count].df = deriv_sin_minus_05;
            } else {
                eqs[count].f = NULL;
                eqs[count].df = NULL;
            }
            
            count++;
        }
    }
    
    fclose(file);
    return count;
}