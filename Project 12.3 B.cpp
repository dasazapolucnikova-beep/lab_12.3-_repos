#include <iostream>
#include <iomanip>
#include <Windows.h>
#include "student_12_3.h"

using namespace std;

static int InputMenuChoice()
{
    int choice;
    while (true)
    {
        cout << "Ваш вибір (0-6): ";
        if (cin >> choice && choice >= 0 && choice <= 6)
            return choice;

        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Помилка! Введіть число від 0 до 6.\n";
    }
}

int main()
{
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    char dataFname[100] = "students.dat";
    char indexFname[100] = "students.idx";

    cout << "Введіть ім'я основного бінарного файлу даних: ";
    cin >> setw(99) >> dataFname;

    int menuItem;
    do
    {
        cout << "\n================ МЕНЮ (Завдання 12.3, Варіант 10) ================\n";
        cout << "1. Сформувати файл даних з клавіатури\n";
        cout << "2. Переглянути файл даних (таблиця)\n";
        cout << "3. Фізично впорядкувати файл (сер. бал ↑, курс ↑, прізвище ↓)\n";
        cout << "4. Побудувати індексний файл та переглянути за індексом\n";
        cout << "5. Бінарний пошук студента у фізично впорядкованому файлі\n";
        cout << "6. Змінити ім'я основного файлу даних\n";
        cout << "0. Вихід\n";
        cout << "==================================================================\n";

        menuItem = InputMenuChoice();

        switch (menuItem)
        {
        case 1:
            CreateStudentsBIN(dataFname);
            break;

        case 2:
            PrintStudentsBIN(dataFname);
            break;

        case 3:
            PhysicalSortBIN(dataFname);
            cout << "Файл фізично впорядковано!\n";
            PrintStudentsBIN(dataFname);
            break;

        case 4:
            cout << "Введіть ім'я індексного файлу: ";
            cin >> setw(99) >> indexFname;
            BuildIndexBIN(dataFname, indexFname);
            cout << "Індексний файл побудовано! Відсортований вигляд:\n";
            PrintIndexedStudentsBIN(dataFname, indexFname);
            break;

        case 5:
        {
            char targetSurname[50];
            int targetCourse;
            double targetAvg;

            cout << "Введіть прізвище студента для пошуку: ";
            cin >> setw(49) >> targetSurname;

            cout << "Введіть курс (1-6): ";
            while (!(cin >> targetCourse) || targetCourse < 1 || targetCourse > 6)
            {
                cin.clear();
                cin.ignore(10000, '\n');
                cout << "Помилка! Введіть ціле число від 1 до 6: ";
            }

            cout << "Введіть середній бал (наприклад, 4.333333 або 4.0): ";
            while (!(cin >> targetAvg) || targetAvg < 2.0 || targetAvg > 5.0)
            {
                cin.clear();
                cin.ignore(10000, '\n');
                cout << "Помилка! Введіть число від 2.0 до 5.0: ";
            }

            // Для коректної роботи бінарного пошуку файл має бути фізично впорядкованим
            PhysicalSortBIN(dataFname);
            int foundIdx = BinarySearchStudentBIN(dataFname, targetSurname, targetCourse, targetAvg);

            if (foundIdx != -1)
                cout << "Студента ЗНАЙДЕНО у впорядкованому файлі на позиції №" << (foundIdx + 1) << ".\n";
            else
                cout << "Студента з такими параметрами у файлі НЕ знайдено.\n";
            break;
        }

        case 6:
            cout << "Введіть нове ім'я файлу даних: ";
            cin >> setw(99) >> dataFname;
            break;

        case 0:
            cout << "Роботу завершено.\n";
            break;
        }
    } while (menuItem != 0);

    return 0;
}