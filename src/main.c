#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h> // Для настройки кодировки Windows
#include "functions.h"
#include "methods.h"
#include "io.h"

void clear_screen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

void print_header() {
    printf("====================================================\n");
    printf("         ЛАБОРАТОРНАЯ РАБОТА 10: УРАВНЕНИЯ           \n");
    printf("====================================================\n\n");
}

int main() {
    // Настройка UTF-8 для Windows, чтобы русский текст не ломался
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    Equation eqs[10];
    int eq_count = 0;
    int choice;

    const char *filename = "data/func.txt";
    eq_count = load_equations(filename, eqs, 10);
    
    if (eq_count == 0) {
        printf("Внимание: не удалось загрузить уравнения из файла %s\n", filename);
        printf("Проверьте, что файл существует и формат верный.\n\n");
    }

    do {
        print_header();
        printf("Главное меню:\n");
        printf("1. Показать список уравнений\n");
        printf("2. Решить все уравнения (все методы)\n");
        printf("3. Нарисовать график функции\n");
        printf("4. Выход\n");
        printf("\nВыберите действие (1-4): ");
        
        if (scanf("%d", &choice) != 1) {
            printf("Ошибка: введите число!\n");
            while (getchar() != '\n');
            continue;
        }

        switch (choice) {
            case 1:
                clear_screen();
                printf("--- СПИСОК УРАВНЕНИЙ ---\n");
                for (int i = 0; i < eq_count; i++) {
                    printf("%d. %s\n", eqs[i].id, eqs[i].name);
                }
                printf("\nНажмите Enter для возврата в меню...");
                while (getchar() != '\n'); getchar();
                break;

            case 2:
                clear_screen();
                printf("--- РЕШЕНИЕ УРАВНЕНИЙ ---\n");
                if (eq_count == 0) {
                    printf("Нет загруженных уравнений.\n");
                } else {
                    for (int i = 0; i < eq_count; i++) {
                        printf("\nУравнение: %s\n", eqs[i].name);
                        
                        // Для примера берем отрезок [1.0, 2.0] (в идеале читать из файла)
                        double a = 1.0; 
                        double b = 2.0;
                        double eps = 0.0001;

                        if (!check_interval(eqs[i], a, b)) {
                            printf("  Ошибка: на концах отрезка [%g, %g] одинаковые знаки.\n", a, b);
                            continue;
                        }

                        // Вызов методов
                        Result res_bisect = solve_bisection(eqs[i], a, b, eps);
                        
                        // Временно вызываем заглушки для других методов, 
                        // пока второй сокомандник их не дописал. 
                        // (Когда он напишет, эти строки заработают)
                        Result res_chords = solve_chords(eqs[i], a, b, eps);
                        Result res_newton = solve_newton(eqs[i], a, b, eps);

                        // Вывод красивой таблицы
                        print_results_table(eqs[i], a, b, res_bisect, res_chords, res_newton);
                        
                        // Сохранение в отчет
                        save_report("report.txt", eqs[i], a, b, res_bisect, res_chords, res_newton);
                    }
                    printf("\nОтчет сохранен в report.txt\n");
                }
                printf("\nНажмите Enter для возврата в меню...");
                while (getchar() != '\n'); getchar();
                break;

            case 3:
                clear_screen();
                printf("--- ГРАФИК ---\n");
                if (eq_count > 0) {
                    // Рисуем график для первого уравнения
                    draw_graph(eqs[0], 1.0, 2.0);
                } else {
                    printf("Нет уравнений для отрисовки.\n");
                }
                printf("\nНажмите Enter для возврата в меню...");
                while (getchar() != '\n'); getchar();
                break;

            case 4:
                printf("Выход из программы. До свидания!\n");
                break;

            default:
                printf("Неверный выбор. Попробуйте снова.\n");
        }

    } while (choice != 4);

    return 0;
}