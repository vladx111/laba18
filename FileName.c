#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <locale.h>
#include <time.h>
#include <string.h>

struct point
{
    float x;
    float y;
    char name;
};

typedef struct point Point;

void put_point(Point z);
float dist(Point z, Point w);
Point middle(Point z, Point w);
void quarter(Point z);
void zadanie2(void);
void center(char s[]);

int main()
{
    setlocale(LC_ALL, "");

    Point a, b, c;

    a.name = 'A';
    b.name = 'B';

    printf("Введите координаты точки A: ");
    scanf("%f%f", &a.x, &a.y);

    printf("Введите координаты точки B: ");
    scanf("%f%f", &b.x, &b.y);

    put_point(a);
    put_point(b);

    printf("Расстояние: %.2f\n", dist(a, b));

    c = middle(a, b);

    printf("Середина отрезка:\n");
    put_point(c);

    quarter(a);
    quarter(b);
    quarter(c);

    zadanie2();

    return 0;
}

void put_point(Point z)
{
    printf("Точка %c (%.1f, %.1f)\n", z.name, z.x, z.y);
}

float dist(Point z, Point w)
{
    float x, y;

    x = z.x - w.x;
    y = z.y - w.y;

    return sqrtf(x * x + y * y);
}

Point middle(Point z, Point w)
{
    Point c;

    c.name = 'C';
    c.x = (z.x + w.x) / 2;
    c.y = (z.y + w.y) / 2;

    return c;
}

void quarter(Point z)
{
    if (z.x > 0 && z.y > 0)
        printf("Точка %c в первой четверти\n", z.name);

    else if (z.x < 0 && z.y > 0)
        printf("Точка %c во второй четверти\n", z.name);

    else if (z.x < 0 && z.y < 0)
        printf("Точка %c в третьей четверти\n", z.name);

    else if (z.x > 0 && z.y < 0)
        printf("Точка %c в четвертой четверти\n", z.name);

    else if (z.x == 0 && z.y == 0)
        printf("Точка %c в начале координат\n", z.name);

    else
        printf("Точка %c лежит на оси\n", z.name);
}

void center(char s[])
{
    int i, n, left, right;

    n = (int)mbstowcs(NULL, s, 0);

    if (n < 0)
        n = (int)strlen(s);

    left = (80 - n) / 2;
    right = 80 - n - left;

    for (i = 0; i < left; i++)
        printf("*");

    printf("%s", s);

    for (i = 0; i < right; i++)
        printf("*");

    printf("\n");
}

void zadanie2()
{
    time_t t;
    struct tm* mytime;

    char s[200];

    char* week[] = {
        "Воскресенье", "Понедельник", "Вторник",
        "Среда", "Четверг", "Пятница", "Суббота"
    };

    char* month[] = {
        "января", "февраля", "марта",
        "апреля", "мая", "июня",
        "июля", "августа", "сентября",
        "октября", "ноября", "декабря"
    };

    char* rim[] = {
        "I", "II", "III", "IV", "V", "VI",
        "VII", "VIII", "IX", "X", "XI", "XII"
    };

    int days[] = {
        31, 28, 31, 30, 31, 30,
        31, 31, 30, 31, 30, 31
    };

    int d, m, y, h, min, sec;
    int k, i, day, hours, minutes;
    int seconds, season;

    t = time(NULL);
    mytime = localtime(&t);

    d = mytime->tm_mday;
    m = mytime->tm_mon;
    y = mytime->tm_year + 1900;
    h = mytime->tm_hour;
    min = mytime->tm_min;
    sec = mytime->tm_sec;

    if ((y % 4 == 0 && y % 100 != 0) || y % 400 == 0)
        days[1] = 29;

    printf("\n");

    center("");

    sprintf(s, "Текущее время %02d:%02d:%02d", h, min, sec);
    center(s);

    sprintf(s, "%s", week[mytime->tm_wday]);
    center(s);

    sprintf(s, "%02d.%02d.%d", d, m + 1, y);
    center(s);

    sprintf(s, "%d %s", d, month[m]);
    center(s);

    sprintf(s, "Сегодня %d-й день %d года",
        mytime->tm_yday + 1, y);
    center(s);

    if (mytime->tm_wday == 0)
    {
        sprintf(s, "Сегодня воскресенье");
    }
    else
    {
        seconds = (7 - mytime->tm_wday) * 86400;
        seconds -= h * 3600 + min * 60 + sec;

        day = seconds / 86400;
        hours = seconds % 86400 / 3600;

        sprintf(s, "До воскресенья %d дней и %d часов",
            day, hours);
    }

    center(s);

    k = h * 60 + min - 8 * 60;

    if (k >= 0)
    {
        hours = k / 60;
        minutes = k % 60;

        sprintf(s, "С первой пары прошло %d часов %d минут",
            hours, minutes);
    }
    else
        sprintf(s, "Первая пара еще не началась");

    center(s);

    sprintf(s, "До Нового года осталось %d месяцев и %d дней",
        11 - m, days[m] - d + 1);
    center(s);

    seconds = (9 * 60 + 30) * 60 - (h * 3600 + min * 60 + sec);

    if (h < 8)
        sprintf(s, "Пара еще не началась");

    else if (seconds > 0)
        sprintf(s, "До конца пары %d минут и %d секунд",
            seconds / 60, seconds % 60);

    else
        sprintf(s, "Первая пара закончилась");

    center(s);

    sprintf(s, "До конца месяца %d дней, до конца года %d месяцев",
        days[m] - d, 11 - m);
    center(s);

    sprintf(s, "%s %d", rim[m], y);
    center(s);

    if (m == 11 || m == 0 || m == 1)
        sprintf(s, "Зима %02d", y % 100);

    else if (m >= 2 && m <= 4)
        sprintf(s, "Весна %02d", y % 100);

    else if (m >= 5 && m <= 7)
        sprintf(s, "Лето %02d", y % 100);

    else
        sprintf(s, "Осень %02d", y % 100);

    center(s);

    season = d;

    if (m == 11)
        sprintf(s, "Идет %d-й день зимы", season);

    else if (m <= 1)
    {
        season += 31;

        if (m == 1)
            season += 31;

        sprintf(s, "Идет %d-й день зимы", season);
    }

    else if (m <= 4)
    {
        for (i = 2; i < m; i++)
            season += days[i];

        sprintf(s, "Идет %d-й день весны", season);
    }

    else if (m <= 7)
    {
        for (i = 5; i < m; i++)
            season += days[i];

        sprintf(s, "Идет %d-й день лета", season);
    }

    else
    {
        for (i = 8; i < m; i++)
            season += days[i];

        sprintf(s, "Идет %d-й день осени", season);
    }

    center(s);
    center("");
}