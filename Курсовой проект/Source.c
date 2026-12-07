#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <locale.h>
#include <time.h>

#define N 200
#define W 60
#define H 20

double Y(double x) {
    if (x <= 0) return NAN;
    return log(x) + sqrt(x) - 1.0 / (x + 1.0);
}

double V(double x) {
    if (x <= -1.0) return cos(x) / (1.0 + x * x);
    if (x < 1.0) return x * x - 0.5;
    return log(x) - 1.0 / (x + 1.0);
}

int tabl(double (*f)(double), double a, double b, double h, int type, double x[], double y[]) {
    int k = 0;
    for (double cur = a; cur <= b + 1e-9 && k < N; cur += h) {
        int ok = 0;
        if (type == 1 && cur >= a - 1e-9 && cur <= b + 1e-9) ok = 1;
        if (type == 2 && cur > a + 1e-9 && cur < b - 1e-9) ok = 1;
        if (type == 3 && cur >= a - 1e-9 && cur < b - 1e-9) ok = 1;
        if (type == 4 && cur > a + 1e-9 && cur <= b + 1e-9) ok = 1;

        if (ok) {
            x[k] = cur;
            y[k] = f(cur);
            k++;
        }
    }
    return k;
}

void graph(double (*f)(double), double x1, double x2, char name) {
    double yb[W];
    int found = 0;
    double mn = 0, mx = 0;

    for (int i = 0; i < W; i++) {
        double x = x1 + (x2 - x1) * i / (W - 1);
        yb[i] = f(x);
        if (!isnan(yb[i])) {
            if (!found) {
                mn = mx = yb[i];
                found = 1;
            }
            else {
                if (yb[i] < mn) mn = yb[i];
                if (yb[i] > mx) mx = yb[i];
            }
        }
    }

    if (!found) {
        printf("Нет точек для графика\n");
        return;
    }
    if (mn == mx) {
        mn -= 1.0;
        mx += 1.0;
    }

    char g[H][W];
    for (int r = 0; r < H; r++)
        for (int c = 0; c < W; c++)
            g[r][c] = ' ';

    if (mn <= 0 && mx >= 0) {
        int r0 = (int)(mx / (mx - mn) * (H - 1));
        for (int c = 0; c < W; c++) g[r0][c] = '-';
    }
    if (x1 <= 0 && x2 >= 0) {
        int c0 = (int)(-x1 / (x2 - x1) * (W - 1));
        for (int r = 0; r < H; r++) g[r][c0] = '|';
    }

    for (int c = 0; c < W; c++) {
        if (!isnan(yb[c])) {
            int r = (int)((mx - yb[c]) / (mx - mn) * (H - 1));
            if (r >= 0 && r < H) g[r][c] = '*';
        }
    }

    printf("\nГрафик %c(x):\n\n", name);
    for (int r = 0; r < H; r++) {
        double ty = mx - (mx - mn) * r / (H - 1);
        printf("%8.2lf |", ty);
        for (int c = 0; c < W; c++) putchar(g[r][c]);
        printf("\n");
    }
    printf("         ");
    for (int c = 0; c <= W; c++) printf("-");
    printf("\n          %.2lf%*s%.2lf\n", x1, W - 10, "", x2);
}

void sort_arr(double x[], double y[], int n, int mode) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            int swap = 0;
            if (!isnan(y[j + 1]) && isnan(y[j])) swap = 1;
            else if (!isnan(y[j]) && !isnan(y[j + 1])) {
                if (mode == 1 && y[j] > y[j + 1]) swap = 1;
                if (mode == 2 && y[j] < y[j + 1]) swap = 1;
            }
            if (swap) {
                double t = y[j]; y[j] = y[j + 1]; y[j + 1] = t;
                t = x[j]; x[j] = x[j + 1]; x[j + 1] = t;
            }
        }
    }
}

void shift_right(double x[], double y[], int n) {
    int idx = -1;
    for (int i = 0; i < n; i++) {
        if (!isnan(y[i])) {
            if (idx == -1 || fabs(y[i]) < fabs(y[idx])) {
                idx = i;
            }
        }
    }
    if (idx <= 0) return;

    int k = n - idx;
    double nx[N], ny[N];
    for (int i = 0; i < n; i++) {
        nx[(i + k) % n] = x[i];
        ny[(i + k) % n] = y[i];
    }
    for (int i = 0; i < n; i++) {
        x[i] = nx[i];
        y[i] = ny[i];
    }
}

int find_val(double y[], int n, double val) {
    for (int i = 0; i < n; i++) {
        if (!isnan(y[i]) && fabs(y[i] - val) < 1e-5) return i;
    }
    return -1;
}

double avg_val(double y[], int n) {
    double sum = 0;
    int cnt = 0;
    for (int i = 0; i < n; i++) {
        if (!isnan(y[i])) {
            sum += y[i];
            cnt++;
        }
    }
    if (cnt == 0) return NAN;
    return sum / cnt;
}

int main() {
    setlocale(LC_ALL, "RUS");
    srand((unsigned)time(NULL));

    double (*f)(double) = Y;
    char fname = 'Y';
    int ch;

    while (1) {
        printf("\n=== Вариант 23 | Функция: %c(x) ===\n", fname);
        printf("1 - Выбрать функцию (Y / V)\n");
        printf("2 - Значение в точке\n");
        printf("3 - Таблица\n");
        printf("4 - График\n");
        printf("5 - Массив\n");
        printf("0 - Выход\n");
        printf("Выбор: ");
        if (scanf("%d", &ch) != 1) {
            while (getchar() != '\n');
            continue;
        }
        if (ch == 0) break;

        if (ch == 1) {
            int k;
            printf("1 - Y(x), 2 - V(x): ");
            if (scanf("%d", &k) == 1) {
                if (k == 1) { f = Y; fname = 'Y'; }
                else if (k == 2) { f = V; fname = 'V'; }
            }
        }
        else if (ch == 2) {
            double x;
            printf("x = ");
            if (scanf("%lf", &x) == 1) {
                double r = f(x);
                if (isnan(r)) printf("%c(%.4lf) не определена\n", fname, x);
                else printf("%c(%.4lf) = %.6lf\n", fname, x, r);
            }
        }
        else if (ch == 3) {
            double a, b, h;
            int type;
            printf("a, b, h: ");
            if (scanf("%lf %lf %lf", &a, &b, &h) == 3 && h > 0 && a <= b) {
                printf("Промежуток (1-[a;b], 2-(a;b), 3-[a;b), 4-(a;b]): ");
                if (scanf("%d", &type) == 1 && type >= 1 && type <= 4) {
                    double x[N], y[N];
                    int cnt = tabl(f, a, b, h, type, x, y);
                    printf("\n     x      |    %c(x)\n", fname);
                    printf("------------+-------------\n");
                    for (int i = 0; i < cnt; i++) {
                        if (isnan(y[i])) printf("%10.4lf | не опред.\n", x[i]);
                        else printf("%10.4lf | %11.6lf\n", x[i], y[i]);
                    }
                }
            }
        }
        else if (ch == 4) {
            double x1, x2;
            printf("x1 и x2: ");
            if (scanf("%lf %lf", &x1, &x2) == 2 && x1 < x2) {
                graph(f, x1, x2, fname);
            }
        }
        else if (ch == 5) {
            int mode, n = 0;
            double x[N], y[N];

            printf("\n1 - 10 точек (xmin + i*dx)\n");
            printf("2 - Вручную\n");
            printf("3 - Случайно [a; b]\n");
            printf("4 - Равномерно [a; b]\n");
            printf("5 - Из файла\n");
            printf("Выбор: ");
            if (scanf("%d", &mode) != 1) {
                while (getchar() != '\n');
                continue;
            }

            if (mode == 1) {
                double xmin, dx;
                printf("xmin и dx: ");
                if (scanf("%lf %lf", &xmin, &dx) == 2) {
                    n = 10;
                    for (int i = 0; i < n; i++) x[i] = xmin + i * dx;
                }
            }
            else if (mode == 2) {
                printf("Кол-во элементов (1..%d): ", N);
                if (scanf("%d", &n) == 1 && n >= 1 && n <= N) {
                    for (int i = 0; i < n; i++) {
                        printf("x[%d] = ", i);
                        scanf("%lf", &x[i]);
                    }
                }
                else n = 0;
            }
            else if (mode == 3 || mode == 4) {
                double a, b;
                printf("Кол-во, a, b: ");
                if (scanf("%d %lf %lf", &n, &a, &b) == 3 && n >= 1 && n <= N && a <= b) {
                    for (int i = 0; i < n; i++) {
                        if (mode == 3) x[i] = a + (b - a) * rand() / RAND_MAX;
                        else x[i] = (n == 1) ? a : a + (b - a) * i / (n - 1);
                    }
                }
                else n = 0;
            }
            else if (mode == 5) {
                char fn[64];
                printf("Файл: ");
                scanf("%63s", fn);
                FILE* fp = fopen(fn, "r");
                if (fp) {
                    while (n < N && fscanf(fp, "%lf", &x[n]) == 1) n++;
                    fclose(fp);
                }
            }

            if (n <= 0) {
                printf("Нет данных\n");
                continue;
            }

            for (int i = 0; i < n; i++) y[i] = f(x[i]);

            while (1) {
                printf("\n # |     x      |    %c(x)\n", fname);
                printf("---+------------+-------------\n");
                for (int i = 0; i < n; i++) {
                    if (isnan(y[i])) printf("%2d | %10.4lf | не опред.\n", i + 1, x[i]);
                    else printf("%2d | %10.4lf | %11.6lf\n", i + 1, x[i], y[i]);
                }

                printf("\n1 - Сдвиг вправо (min по модулю в начало)\n");
                printf("2 - Сортировка по возрастанию\n");
                printf("3 - Сортировка по убыванию\n");
                printf("4 - Поиск значения\n");
                printf("5 - Среднее значение\n");
                printf("6 - Записать в файл\n");
                printf("0 - Назад\n");
                printf("Выбор: ");

                int op;
                if (scanf("%d", &op) != 1) {
                    while (getchar() != '\n');
                    continue;
                }
                if (op == 0) break;

                if (op == 1) shift_right(x, y, n);
                else if (op == 2) sort_arr(x, y, n, 1);
                else if (op == 3) sort_arr(x, y, n, 2);
                else if (op == 4) {
                    double val;
                    printf("Значение: ");
                    if (scanf("%lf", &val) == 1) {
                        int idx = find_val(y, n, val);
                        if (idx == -1) printf("Не найдено\n");
                        else printf("Индекс %d (x = %.4lf, y = %.6lf)\n", idx, x[idx], y[idx]);
                    }
                }
                else if (op == 5) {
                    double avg = avg_val(y, n);
                    if (isnan(avg)) printf("Нет значений\n");
                    else printf("Среднее = %.6lf\n", avg);
                }
                else if (op == 6) {
                    char out[64];
                    printf("Имя файла: ");
                    scanf("%63s", out);
                    FILE* fp = fopen(out, "w");
                    if (fp) {
                        for (int i = 0; i < n; i++) {
                            if (isnan(y[i])) fprintf(fp, "%d: x = %.4lf | не опред.\n", i + 1, x[i]);
                            else fprintf(fp, "%d: x = %.4lf | y = %.6lf\n", i + 1, x[i], y[i]);
                        }
                        fclose(fp);
                        printf("Записано\n");
                    }
                }
            }
        }
    }

    return 0;
}