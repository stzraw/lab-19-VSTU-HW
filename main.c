#include <stdio.h>
#include <locale.h>
#include <math.h>
#include <time.h>

#define MAXSOTR 10

typedef struct
{
    char fam[30];
    char imya[30];
    char otch[30];
    char dolzh[40];
    float zarplata;
    int den;
    int mes;
    int god;
} Sotrudnik;

double fun(double x);
int checkdata(int d, int m, int y, int tekyear);
int writefile(const char *fname, Sotrudnik *arr, int size);

int main()
{
    int choice, mode, i, n, ty;
    double a, b, h, x;
    FILE *out;
    time_t t;
    struct tm *mytime;
    Sotrudnik staff[MAXSOTR];

    setlocale(LC_ALL, ".UTF8");

    do
    {
        printf("\n===== ЛАБОРАТОРНАЯ РАБОТА (ЗАПИСЬ В ФАЙЛ) =====\n");
        printf("1 - Задание 1 (Дозапись числа 12.56 в number.txt)\n");
        printf("2 - Задание 2, вар.3 (Табулирование в temp.txt)\n");
        printf("3 - Задание 3 (Запись структуры «Сотрудник» в sotrudniki.txt)\n");
        printf("0 - Выход\n");
        printf("Выберите пункт: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Ошибка ввода. Программа завершена.\n");
            return 0;
        }

        switch (choice)
        {
            case 1:
                if ((out = fopen("number.txt", "at")) == NULL)
                {
                    printf("Ошибка открытия файла number.txt\n");
                    break;
                }
                fprintf(out, "%.2f\n", 12.56);
                fclose(out);
                printf("Число 12.56 добавлено в файл number.txt\n");
                break;

            case 2:
                printf("\nФункция: y = 1.8*x^2 - sin(10*x) (вариант 3: [0.2; 2.2])\n");
                printf("Введите начало, конец интервала и шаг (a b h): ");
                if (scanf("%lf %lf %lf", &a, &b, &h) != 3 || a >= b || h <= 0.0)
                {
                    printf("Ошибка: должно быть a < b и h > 0\n");
                    break;
                }
                printf("Режим (1 - новый файл, 2 - дозапись): ");
                if (scanf("%d", &mode) != 1 || (mode != 1 && mode != 2))
                {
                    printf("Ошибка: выберите 1 или 2\n");
                    break;
                }

                if ((out = fopen("temp.txt", (mode == 1) ? "wt" : "at")) == NULL)
                {
                    printf("Ошибка открытия файла temp.txt\n");
                    break;
                }
                fprintf(out, "-----------------\n|   x   |  f(x) |\n-----------------\n");
                for (x = a; x <= b + h * 0.0001; x += h)
                {
                    fprintf(out, "|%7.3lf|%7.3lf|\n", x, fun(x));
                }
                fprintf(out, "-----------------\n");
                fclose(out);
                printf("Таблица записана в файл temp.txt\n");
                break;

            case 3:
                t = time(NULL);
                mytime = localtime(&t);
                if (mytime == NULL)
                {
                    printf("Не удалось определить текущую дату.\n");
                    break;
                }
                ty = mytime->tm_year + 1900;

                printf("\nВведите количество записей (1..%d): ", MAXSOTR);
                if (scanf("%d", &n) != 1 || n < 1 || n > MAXSOTR)
                {
                    printf("Ошибка: введите число от 1 до %d\n", MAXSOTR);
                    break;
                }

                for (i = 0; i < n; i++)
                {
                    printf("\nСотрудник %d (строки без пробелов, например Инженер_1):\n", i + 1);
                    printf("ФИО: ");
                    if (scanf("%29s %29s %29s", staff[i].fam, staff[i].imya, staff[i].otch) != 3)
                    {
                        printf("Ошибка ввода ФИО.\n");
                        break;
                    }
                    printf("Должность и зарплата: ");
                    if (scanf("%39s %f", staff[i].dolzh, &staff[i].zarplata) != 2 ||
                        staff[i].zarplata < 0.0f)
                    {
                        printf("Ошибка ввода должности или зарплаты.\n");
                        break;
                    }
                    printf("Дата рождения (день месяц год): ");
                    if (scanf("%d %d %d", &staff[i].den, &staff[i].mes, &staff[i].god) != 3 ||
                        checkdata(staff[i].den, staff[i].mes, staff[i].god, ty) == 0)
                    {
                        printf("Некорректная дата рождения.\n");
                        break;
                    }
                }
                if (i < n)
                {
                    break;
                }

                if (writefile("sotrudniki.txt", staff, n) == 0)
                {
                    printf("Ошибка открытия файла sotrudniki.txt\n");
                }
                else
                {
                    printf("Данные записаны в файл sotrudniki.txt\n");
                }
                break;

            case 0:
                printf("Завершение работы.\n");
                break;

            default:
                printf("Ошибка: неверный пункт меню.\n");
                break;
        }
    } while (choice != 0);
    return 0;
}

double fun(double x)
{
    return 1.8 * x * x - sin(10.0 * x);
}

int checkdata(int d, int m, int y, int tekyear)
{
    if (m < 1 || m > 12 || d < 1 || d > 31 || y < 1900 || y > tekyear)
    {
        return 0;
    }
    return 1;
}

int writefile(const char *fname, Sotrudnik *arr, int size)
{
    FILE *out;
    int i;

    if ((out = fopen(fname, "wt")) == NULL)
    {
        return 0;
    }
    for (i = 0; i < size; i++)
    {
        fprintf(out, "ФИО: %s %s %s ; Должность: %s ; Зарплата: %.2f ; Дата: %02d:%02d:%04d\n",
                arr[i].fam, arr[i].imya, arr[i].otch, arr[i].dolzh,
                arr[i].zarplata, arr[i].den, arr[i].mes, arr[i].god);
    }
    fclose(out);
    return 1;
}