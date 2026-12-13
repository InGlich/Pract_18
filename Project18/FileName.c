#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>
#include <math.h>
#include <time.h>
#include <string.h>
#include <windows.h>

// Точка на плоскости
typedef struct {
    char name;
    float x, y;
} Point;

// Дата рождения
typedef struct {
    int day, month, year;
} Date;

// Сотрудник
typedef struct {
    char surname[50], name[50], patronymic[50];
    int sex;
    char position[50];
    Date birth;
} Employee;

void put_point(Point z) {
    printf("Точка %c (%.1f, %.1f)\n", z.name, z.x, z.y);
}

float dist(Point z, Point w) {
    return sqrtf((z.x - w.x) * (z.x - w.x) +
        (z.y - w.y) * (z.y - w.y));
}

Point middle(Point z, Point w) {
    Point m;
    m.name = 'M';
    m.x = (z.x + w.x) / 2;
    m.y = (z.y + w.y) / 2;
    return m;
}

int quarter(Point z) {
    if (z.x > 0 && z.y > 0) return 1;
    if (z.x < 0 && z.y > 0) return 2;
    if (z.x < 0 && z.y < 0) return 3;
    if (z.x > 0 && z.y < 0) return 4;
    return 0;
}

void put_quarter(Point z) {
    int q = quarter(z);
    if (q == 0)
        printf("%c находится на оси или в начале координат\n", z.name);
    else
        printf("%c: четверть %d\n", z.name, q);
}

void task1(void) {
    Point a = { 'A', 0, 0 }, b = { 'B', 0, 0 }, m;
    printf("\nЗадание 1. Точки\n");
    printf("Введите x и y точки A: ");
    if (scanf("%f %f", &a.x, &a.y) != 2) return;
    printf("Введите x и y точки B: ");
    if (scanf("%f %f", &b.x, &b.y) != 2) return;
    put_point(a);
    put_point(b);
    printf("Расстояние: %.2f\n", dist(a, b));
    m = middle(a, b);
    put_point(m);
    put_quarter(a);
    put_quarter(b);
    put_quarter(m);
}

// Строка из 80 символов, текст посередине
void center(char* text) {
    int left = (80 - (int)strlen(text)) / 2;
    int right = 80 - left - (int)strlen(text);
    for (int i = 0; i < left; i++) printf("*");
    printf("%s", text);
    for (int i = 0; i < right; i++) printf("*");
    printf("\n");
}

void task2(void) {
    const char* months[] = { "января", "февраля", "марта", "апреля",
        "мая", "июня", "июля", "августа", "сентября",
        "октября", "ноября", "декабря" };
    time_t t = time(NULL);
    struct tm* mytime = localtime(&t);
    char s1[80], s2[80];
    if (mytime == NULL) return;

    printf("\nЗадание 2. Дата и время\n");
    sprintf(s1, " Текущее время %02d:%02d:%02d ",
        mytime->tm_hour, mytime->tm_min, mytime->tm_sec);
    sprintf(s2, " Сегодня %d %s ", mytime->tm_mday,
        months[mytime->tm_mon]);

    for (int i = 0; i < 10; i++) {
        if (i == 3) center(s1);
        else if (i == 6) center(s2);
        else center("");
    }
}

int days_month(int month, int year) {
    int days[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    if (month == 2 && (year % 400 == 0 ||
        (year % 4 == 0 && year % 100 != 0))) return 29;
    return days[month - 1];
}

int age(Date birth, struct tm* today) {
    int years = today->tm_year + 1900 - birth.year;
    if (today->tm_mon + 1 < birth.month ||
        (today->tm_mon + 1 == birth.month && today->tm_mday < birth.day))
        years--;
    return years;
}

void put_employee(Employee e, int years) {
    printf("ФИО: %s %s %s\n", e.surname, e.name, e.patronymic);
    printf("Пол: %s\n", e.sex == 1 ? "мужской" : "женский");
    printf("Должность: %s\n", e.position);
    printf("Дата рождения: %02d.%02d.%04d\n",
        e.birth.day, e.birth.month, e.birth.year);
    printf("Возраст: %d\n", years);
}

void task3(void) {
    Employee e;
    time_t t = time(NULL);
    struct tm* today = localtime(&t);
    if (today == NULL) return;

    printf("\nЗадание 3. Сотрудник. Вариант 27\n");
    printf("Введите фамилию, имя и отчество: ");
    if (scanf("%49s %49s %49s", e.surname, e.name, e.patronymic) != 3) return;
    printf("Пол (1 - мужской, 2 - женский): ");
    if (scanf("%d", &e.sex) != 1 || (e.sex != 1 && e.sex != 2)) return;
    printf("Должность (одно слово): ");
    if (scanf("%49s", e.position) != 1) return;
    printf("Дата рождения (день месяц год): ");
    if (scanf("%d %d %d", &e.birth.day, &e.birth.month, &e.birth.year) != 3) return;

    if (e.birth.year < 1 || e.birth.month < 1 || e.birth.month > 12 ||
        e.birth.day < 1 || e.birth.day > days_month(e.birth.month, e.birth.year)) {
        printf("Неверная дата рождения\n");
        return;
    }
    int years = age(e.birth, today);
    if (years < 0) {
        printf("Неверная дата рождения\n");
        return;
    }

    if ((strcmp(e.position, "инженер") == 0 ||
        strcmp(e.position, "Инженер") == 0 ||
        strcmp(e.position, "engineer") == 0) &&
        ((e.sex == 1 && years > 65) || (e.sex == 2 && years > 60))) {
        printf("\nИнженер пенсионного возраста:\n");
        put_employee(e, years);
    }
    else {
        printf("Сотрудник не подходит под условие\n");
    }
}

int main(void) {
    setlocale(LC_ALL, "RUS");
    printf("Практическая работа №18\n");
    task1();
    task2();
    task3();
    return 0;
}
