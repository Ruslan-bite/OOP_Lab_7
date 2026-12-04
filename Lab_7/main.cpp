#include <iostream>
#include <exception>
#include <cstdlib>
#ifdef _WIN32
#include <windows.h>
#endif
#include "TimeFunctions.h"

using namespace std;

// Обробник terminate — викликається, якщо виключення прорвало throw()
void MyTerminate()
{
    cout << "  Помилка: виключення вийшло за межі функції" << endl;
    cout << "  Програму аварійно завершено." << endl;
    exit(1);
}

int main()
{
#ifdef _WIN32
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
#endif
    set_terminate(MyTerminate);

    int hours, minutes;
    cout << "Введіть години: ";
    cin >> hours;
    cout << "Введіть хвилини: ";
    cin >> minutes;
    cout << endl;

    // Функція без специфікації виключень
    cout << "1. Функція без специфікації виключень:" << endl;
    try
    {
        long res = ToSeconds(hours, minutes);
        cout << "  Результат: " << res << " с" << endl;
    }
    catch (const invalid_argument& e)
    {
        cout << "  Помилка (неправильний аргумент): " << e.what() << endl;
    }
    catch (const out_of_range& e)
    {
        cout << "  Помилка (значення поза межами): " << e.what() << endl;
    }

    // Функція зі специфікацією throw(invalid_argument)
    cout << "\n2. Функція зі специфікацією throw(invalid_argument):" << endl;
    try
    {
        long res = ToSecondsStd(hours, minutes);
        cout << "  Результат: " << res << " с" << endl;
    }
    catch (const invalid_argument& e)
    {
        cout << "  Помилка (неправильний аргумент): " << e.what() << endl;
    }

    // Власне виключення — порожній клас
    cout << "\n3. Власне виключення (порожній клас):" << endl;
    try
    {
        long res = ToSecondsEmpty(hours, minutes);
        cout << "  Результат: " << res << " с" << endl;
    }
    catch (const EmptyException&)
    {
        cout << "  Помилка: введено некоректний час (деталей немає, клас порожній)" << endl;
    }

    // Власне виключення — клас із полями
    cout << "\n4. Власне виключення (клас із полями):" << endl;
    try
    {
        long res = ToSecondsParam(hours, minutes);
        cout << "  Результат: " << res << " с" << endl;
    }
    catch (const ParamException& e)
    {
        cout << "  Помилка: " << e.message << endl;
        cout << "  Отримано: " << e.hours << " год, " << e.minutes << " хв" << endl;
    }

    // Власне виключення — спадкоємець invalid_argument
    cout << "\n5. Власне виключення (спадкоємець invalid_argument):" << endl;
    try
    {
        long res = ToSecondsDerived(hours, minutes);
        cout << "  Результат: " << res << " с" << endl;
    }
    catch (const TimeException& e)
    {
        cout << "  Помилка: " << e.what() << endl;
        cout << "  Отримано: " << e.hours << " год, " << e.minutes << " хв" << endl;
    }

    // Функція зі специфікацією throw() — останньою, бо при помилках програма завершується
    cout << "\n6. Функція зі специфікацією throw():" << endl;
    try
    {
        long res = ToSecondsNoThrow(hours, minutes);
        cout << "  Результат: " << res << " с" << endl;
    }
    catch (...)
    {
        cout << "  Помилка: виключення перехоплено" << endl;
    }

    return 0;
}