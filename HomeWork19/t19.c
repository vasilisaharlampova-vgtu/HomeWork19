#include <stdio.h>
#include <string.h>
#include <time.h>
#include <locale.h>
#include <stdlib.h>

#define EMPLOYEE_COUNT 5

struct Employee {
    char surname[50];
    char name[50];
    char patronymic[50];
    char position[100];
    char gender[2];
    struct {
        int day;
        int month;
        int year;
    } hire_date;
};

void inputEmployee(struct Employee* emp) {
    printf("\nВведите данные сотрудника (всё на английском):\n");

    printf("Фамилия (без пробелов): ");
    scanf("%49s", emp->surname);

    printf("Имя (без пробелов): ");
    scanf("%49s", emp->name);

    printf("Отчество (без пробелов): ");
    scanf("%49s", emp->patronymic);

    printf("Должность (без пробелов, используйте _): ");
    scanf("%99s", emp->position);

    printf("Пол (М/Ж): ");
    scanf("%1s", emp->gender);

    printf("Дата приема на работу (дд.мм.гггг): ");
    scanf("%d.%d.%d", &emp->hire_date.day, &emp->hire_date.month, &emp->hire_date.year);
}

int main() {
    setlocale(LC_ALL, "Russian");

    struct Employee employees[EMPLOYEE_COUNT];

    for (int i = 0; i < EMPLOYEE_COUNT; i++) {
        printf("\nСотрудник №%d:\n", i + 1);
        inputEmployee(&employees[i]);
    }

    FILE* file = fopen("employees.txt", "w");
    if (file == NULL) {
        printf("Ошибка открытия файла для записи!\n");
        return 1;
    }

    for (int i = 0; i < EMPLOYEE_COUNT; i++) {
        fprintf(file, "%s %s %s %s %s %d.%d.%d\n",
            employees[i].surname,
            employees[i].name,
            employees[i].patronymic,
            employees[i].position,
            employees[i].gender,
            employees[i].hire_date.day,
            employees[i].hire_date.month,
            employees[i].hire_date.year);
    }

    fclose(file);
    printf("\nДанные успешно записаны в файл 'employees.txt'\n");

    return 0;
}