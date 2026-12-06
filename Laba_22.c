#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>
#include <locale.h>

typedef double (*TFun)(double);

double funcY(double x) {
    if (x <= 0) return 0;
    return log(fabs(sqrt(pow(x, 3))));
}

double funcV(double x) {
    if (x > 1) return sqrt(tan(x * x - 1));
    if (x >= 0) return -2 * x;
    return exp(cos(x));
}

double funcS(double x) {
    if (fabs(x + 1) < 1e-12) return 0;
    double t = (x - 1) / (x + 1);
    return t + pow(t, 3) / 3
        + pow(t, 5) / 5
        + pow(t, 7) / 7;
}

void Out_Rez(TFun f, double a, double b, double h) {
    if (h <= 0 || a > b) {
        printf("Неверный интервал или шаг\n");
        return;
    }

    for (double x = a; x <= b; x += h)
        printf("x = %.2f | y = %.4f\n", x, f(x));
}

void transform(TFun f, double a, double h) {
    double xmin = a, xmax = a;

    for (int i = 1; i <= 10; i++) {
        double x = a + i * h;

        if (f(x) < f(xmin)) xmin = x;
        if (f(x) > f(xmax)) xmax = x;
    }

    printf("Аргумент минимума: %.4f\n", xmin);
    printf("Аргумент максимума: %.4f\n", xmax);
    printf("Среднее аргументов: %.4f\n", (xmin + xmax) / 2);
}

int main() {
    setlocale(LC_CTYPE, "ru_RU.UTF-8");

    double a, b, h, x;
    int k, n;

    TFun funcs[] = { funcY, funcV, funcS };
    TFun f;

    printf("Введите начало, конец и шаг: ");
    scanf("%lf %lf %lf", &a, &b, &h);

    printf("\nY(x):\n");
    Out_Rez(funcY, a, b, h);

    printf("\nV(x):\n");
    Out_Rez(funcV, a, b, h);

    printf("\nS(x):\n");
    Out_Rez(funcS, a, b, h);

    while (1) {
        printf("\n--- МЕНЮ ---\n");
        printf("1 - Вычислить значение\n");
        printf("2 - Табулировать\n");
        printf("3 - Выполнить операцию\n");
        printf("0 - Выход\n");
        printf("Выбор: ");
        scanf("%d", &k);

        if (k == 0) break;
        if (k < 1 || k > 3) continue;

        printf("Выберите функцию (1-Y, 2-V, 3-S): ");
        scanf("%d", &n);

        if (n < 1 || n > 3) continue;

        f = funcs[n - 1];

        if (k == 1) {
            printf("Введите x: ");
            scanf("%lf", &x);
            printf("y = %.4f\n", f(x));
        }

        if (k == 2) {
            printf("Введите начало, конец и шаг: ");
            scanf("%lf %lf %lf", &a, &b, &h);
            Out_Rez(f, a, b, h);
        }

        if (k == 3) {
            printf("Введите начало и шаг: ");
            scanf("%lf %lf", &a, &h);
            transform(f, a, h);
        }
    }

    return 0;
}
