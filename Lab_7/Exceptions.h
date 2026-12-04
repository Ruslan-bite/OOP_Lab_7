#pragma once

/*Реалізувати функцію, яка переводить години та хвилини в секунди. Функція повинна перевіряти передані параметри та генерувати виключення у випадку помилкових. Функцію реалізувати в чотирьох варіантах: без специфікації виключень, зі специфікацією throw(), з конкретною специфікацією зі стандартним виключенням та зі специфікацією з власним виключенням. Власне виключення реалізувати в трьох варіантах: як порожній клас, як незалежний клас із полями-параметрами функції, як спадкоємець від стандартного виключення з полями. Перехоплення й обробку виключень виконує головна функція.*/

#include <stdexcept>
#include <string>

using namespace std;

// Клас для пустого виключення
class EmptyException {};

// Виключення з параметрами часу
class ParamException {
public:
    int hours; // години
    int minutes; // хвилини
    string message;

    ParamException(int h, int m, const string& msg) : hours(h), minutes(m), message(msg) {}
};

// Виключення часу, що наслідує від invalid_argument, з додатковими параметрами
class TimeException : public invalid_argument {
public:
    int hours;
    int minutes;

    TimeException(int h, int m, const string& msg) : invalid_argument(msg), hours(h), minutes(m) {}
};