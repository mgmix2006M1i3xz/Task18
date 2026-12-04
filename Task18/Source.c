#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

// ==========================================
// ЗАДАНИЕ 1. СТРУКТУРА ТОЧКИ НА ПЛОСКОСТИ
// ==========================================

struct point {
    float x;
    float y;
    char name;
};

typedef struct point Point;

// 1.2 Вывод точки на экран
void put_point(Point z) {
    printf("point %c (%.1f, %.1f)\n", z.name, z.x, z.y);
}

// 1.3 Вычисление декартова расстояния между двумя точками
float dist(Point z, Point w) {
    return sqrtf(powf(w.x - z.x, 2) + powf(w.y - z.y, 2));
}

// 1.4 Получение новой точки — середины отрезка между двумя точками
Point mid_point(Point z, Point w) {
    Point m;
    m.name = 'M';
    m.x = (z.x + w.x) / 2.0f;
    m.y = (z.y + w.y) / 2.0f;
    return m;
}

// 1.5* Определение координатной четверти точки
int get_quarter(Point z) {
    if (z.x > 0 && z.y > 0) return 1;
    if (z.x < 0 && z.y > 0) return 2;
    if (z.x < 0 && z.y < 0) return 3;
    if (z.x > 0 && z.y < 0) return 4;
    return 0; // точка лежит на оси координат или в начале координат
}

// ==========================================
// ЗАДАНИЕ 2.3 ВСПОМОГАТЕЛЬНАЯ ФУНКЦИЯ РАМКИ
// ==========================================
// Выводит строку ровно по центру поля шириной 80 символов, заполняя края '*'
void print_centered_box(const char* text) {
    char buffer[128];
    int width = 80;
    int len = (int)strlen(text);

    // Подсчитываем реальное число символов (учитываем кириллицу в UTF-8, где 1 буква = 2 байта)
    int utf8_len = 0;
    for (int i = 0; text[i] != '\0'; i++) {
        if ((text[i] & 0xC0) != 0x80) utf8_len++;
    }

    int pad_total = width - utf8_len - 2; // 2 пробела вокруг текста
    if (pad_total < 2) pad_total = 2;
    int pad_left = pad_total / 2;
    int pad_right = pad_total - pad_left;

    char left_stars[64] = { 0 };
    char right_stars[64] = { 0 };
    memset(left_stars, '*', pad_left);
    memset(right_stars, '*', pad_right);

    sprintf(buffer, "%s %s %s", left_stars, text, right_stars);
    printf("%s\n", buffer);
}

// ==========================================
// ЗАДАНИЕ 3 (ВАРИАНТ 16). СТРУКТУРА «РАБОТНИК»
// ==========================================

typedef struct {
    char surname[50];      // Фамилия работника
    char position[50];     // Должность
    int sign_day;          // Дата подписания контракта (день)
    int sign_month;        // Дата подписания контракта (месяц)
    int sign_year;         // Дата подписания контракта (год)
    int duration_days;     // Срок действия контракта (в днях)
    double salary;         // Оклад
} Worker;

void print_worker(Worker w) {
    printf("Фамилия: %s | Должность: %s | Дата подписания: %02d.%02d.%04d | Срок: %d дн. | Оклад: %.2f руб.\n",
        w.surname, w.position, w.sign_day, w.sign_month, w.sign_year, w.duration_days, w.salary);
}

// ==========================================
// ГЛАВНАЯ ФУНКЦИЯ
// ==========================================
int main() {
    // --- ВЫПОЛНЕНИЕ ЗАДАНИЯ 1 ---
    printf("================ ЗАДАНИЕ 1 ================\n");
    Point b, a;
    a = (Point){ 1.f, 2.f, 'A' };
    b.name = 'B'; b.x = 5; b.y = -3;

    put_point(a);
    put_point(b);
    printf("Расстояние между A и B: %.2f\n", dist(a, b));

    Point p1, p2;
    printf("\nВведите координаты первой точки (x y): ");
    if (scanf("%f %f", &p1.x, &p1.y) == 2) {
        p1.name = 'P';
        printf("Введите координаты второй точки (x y): ");
        scanf("%f %f", &p2.x, &p2.y);
        p2.name = 'Q';

        Point mid = mid_point(p1, p2);
        printf("Середина отрезка PQ: ");
        put_point(mid);

        int q = get_quarter(mid);
        if (q != 0)
            printf("Точка %c находится в %d-й координатной четверти.\n", mid.name, q);
        else
            printf("Точка %c лежит на оси координат.\n", mid.name);
    }

    // --- ВЫПОЛНЕНИЕ ЗАДАНИЯ 2 (2.1, 2.2, 2.3) ---
    printf("\n================ ЗАДАНИЕ 2 ================\n");
    struct tm* mytime;
    time_t t = time(NULL);
    mytime = localtime(&t);

    char line[128];
    const char* weekdays[] = { "Воскресенье", "Понедельник", "Вторник", "Среда", "Четверг", "Пятница", "Суббота" };
    const char* months_gen[] = { "января", "февраля", "марта", "апреля", "мая", "июня",
                                "июля", "августа", "сентября", "октября", "ноября", "декабря" };
    const char* months_roman[] = { "I", "II", "III", "IV", "V", "VI", "VII", "VIII", "IX", "X", "XI", "XII" };
    int days_in_month[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };

    int year = mytime->tm_year + 1900;
    int is_leap = (year % 4 == 0 && (year % 100 != 0 || year % 400 == 0));
    if (is_leap) days_in_month[1] = 29;

    // Рамка шириной 80 символов (Задание 2.3)
    printf("********************************************************************************\n");

    // Базовый вывод времени
    sprintf(line, "Московское время: %02d:%02d:%02d", mytime->tm_hour, mytime->tm_min, mytime->tm_sec);
    print_centered_box(line);

    // 1. День недели (словами)
    sprintf(line, "1. День недели: %s", weekdays[mytime->tm_wday]);
    print_centered_box(line);

    // 2. День, месяц и год через разделитель
    sprintf(line, "2. Дата: %02d.%02d.%04d", mytime->tm_mday, mytime->tm_mon + 1, year);
    print_centered_box(line);

    // 3. День (цифра) и месяц (слово)
    sprintf(line, "3. Сегодня: %d %s", mytime->tm_mday, months_gen[mytime->tm_mon]);
    print_centered_box(line);

    // 4. «сегодня N-й день k года»
    sprintf(line, "4. Сегодня %d-й день %d года", mytime->tm_yday + 1, year);
    print_centered_box(line);

    // 5. «до воскресенья k дней и m часов»
    int days_to_sun = (mytime->tm_wday == 0) ? 0 : (6 - mytime->tm_wday);
    int hours_to_sun = (mytime->tm_wday == 0) ? 0 : (23 - mytime->tm_hour);
    sprintf(line, "5. До воскресенья %d дн. и %d ч.", days_to_sun, hours_to_sun);
    print_centered_box(line);

    // 6. «с первой пары прошло k часов m минут» (начало 1-й пары в 08:30)
    int now_mins = mytime->tm_hour * 60 + mytime->tm_min;
    int first_pair_mins = 8 * 60 + 30;
    int diff_pair = (now_mins >= first_pair_mins) ? (now_mins - first_pair_mins) : 0;
    sprintf(line, "6. С первой пары прошло %d ч. %d мин.", diff_pair / 60, diff_pair % 60);
    print_centered_box(line);

    // 7. «до Нового года осталось m месяцев и k дней»
    int rem_months = 11 - mytime->tm_mon;
    int rem_days = days_in_month[mytime->tm_mon] - mytime->tm_mday;
    sprintf(line, "7. До Нового года осталось %d мес. и %d дн.", rem_months, rem_days);
    print_centered_box(line);

    // 8. «до конца пары m минут и s секунд» (считаем для текущей полуторачасовой пары от начала часа)
    int rem_pair_mins = 59 - mytime->tm_min;
    int rem_pair_secs = 59 - mytime->tm_sec;
    sprintf(line, "8. До конца часа/пары %d мин. и %d сек.", rem_pair_mins, rem_pair_secs);
    print_centered_box(line);

    // 9. «до конца месяца d дней, до конца года m месяцев»
    sprintf(line, "9. До конца месяца %d дн., до конца года %d мес.", rem_days, rem_months);
    print_centered_box(line);

    // 10. Месяц (римская цифра) и год (число)
    sprintf(line, "10. Месяц и год: %s %d", months_roman[mytime->tm_mon], year);
    print_centered_box(line);

    // 11. Время года и две последние цифры года
    const char* season = "зима";
    if (mytime->tm_mon >= 2 && mytime->tm_mon <= 4) season = "весна";
    else if (mytime->tm_mon >= 5 && mytime->tm_mon <= 7) season = "лето";
    else if (mytime->tm_mon >= 8 && mytime->tm_mon <= 10) season = "осень";
    sprintf(line, "11. Время года: %s '%02d", season, year % 100);
    print_centered_box(line);

    // 12. «идет k день зимы/весны/лета/осени»
    int season_day = mytime->tm_mday;
    if (mytime->tm_mon == 0) season_day += 31; // январь (+ декабрь)
    else if (mytime->tm_mon == 1) season_day += 31 + 31; // февраль (+ дек, янв)
    else if (mytime->tm_mon == 3 || mytime->tm_mon == 6 || mytime->tm_mon == 9) season_day += 31;
    else if (mytime->tm_mon == 4 || mytime->tm_mon == 7 || mytime->tm_mon == 10) season_day += 61;
    sprintf(line, "12. Идет %d-й день сезона (%s)", season_day, season);
    print_centered_box(line);

    printf("********************************************************************************\n");

    // --- ВЫПОЛНЕНИЕ ЗАДАНИЯ 3 (ВАРИАНТ 16: «РАБОТНИК») ---
    printf("\n================ ЗАДАНИЕ 3 (ВАРИАНТ 16) ================\n");
    Worker w1;

    printf("Введите фамилию работника: ");
    scanf("%49s", w1.surname);

    printf("Введите должность: ");
    scanf("%49s", w1.position);

    printf("Введите дату подписания контракта (ДД ММ ГГГГ через пробел): ");
    scanf("%d %d %d", &w1.sign_day, &w1.sign_month, &w1.sign_year);

    printf("Введите срок действия контракта (в днях): ");
    scanf("%d", &w1.duration_days);

    printf("Введите оклад: ");
    scanf("%lf", &w1.salary);

    printf("\nВведенная запись «Работник»:\n");
    print_worker(w1);

    // Проверка условия из 16 варианта (истекает ли контракт в течение 5 дней от текущей даты)
    struct tm sign_tm = { 0 };
    sign_tm.tm_mday = w1.sign_day + w1.duration_days;
    sign_tm.tm_mon = w1.sign_month - 1;
    sign_tm.tm_year = w1.sign_year - 1900;
    time_t end_time = mktime(&sign_tm);

    double diff_days = difftime(end_time, t) / (60.0 * 60.0 * 24.0);
    if (diff_days >= 0 && diff_days <= 5.0) {
        printf("ВНИМАНИЕ: Срок контракта истекает в течение 5 дней (осталось %.1f дн.)!\n", diff_days);
    }
    else if (diff_days < 0) {
        printf("Срок контракта уже истек.\n");
    }
    else {
        printf("До окончания контракта осталось %.0f дн. (более 5 дней).\n", diff_days);
    }

    return 0;
}
