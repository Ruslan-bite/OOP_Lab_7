#include "TimeFunctions.h"

// Перетворення часу в секунди без вказівки винятків
long ToSeconds(int hours, int minutes)
{
    if (hours < 0)
        throw invalid_argument("Години не можуть бути від'ємними");
    if (minutes < 0 || minutes > 59)
        throw out_of_range("Хвилини повинні бути в межах 0..59");
    return hours * 3600L + minutes * 60L;
}

// Функція з throw() - ризикована при некоректних параметрах
long ToSecondsNoThrow(int hours, int minutes) throw()
{
    if (hours < 0 || minutes < 0 || minutes > 59)
        throw invalid_argument("Неправильні години або хвилини");
    return hours * 3600L + minutes * 60L;
}

// Функція з виключенням invalid_argument
long ToSecondsStd(int hours, int minutes) throw(invalid_argument)
{
    if (hours < 0)
        throw invalid_argument("Години не можуть бути від'ємними");
    if (minutes < 0 || minutes > 59)
        throw invalid_argument("Хвилини повинні бути в межах 0..59");
    return hours * 3600L + minutes * 60L;
}

// Функція, що кидає власне порожнє виключення
long ToSecondsEmpty(int hours, int minutes) throw(EmptyException)
{
    if (hours < 0 || minutes < 0 || minutes > 59)
        throw EmptyException();
    return hours * 3600L + minutes * 60L;
}

// Функція з власним виключенням із параметрами
long ToSecondsParam(int hours, int minutes) throw(ParamException)
{
    if (hours < 0)
        throw ParamException(hours, minutes, "Години не можуть бути від'ємними");
    if (minutes < 0 || minutes > 59)
        throw ParamException(hours, minutes, "Хвилини повинні бути в межах 0..59");
    return hours * 3600L + minutes * 60L;
}

// Функція з власним виключенням-нащадком стандартного
long ToSecondsDerived(int hours, int minutes) throw(TimeException)
{
    if (hours < 0)
        throw TimeException(hours, minutes, "Години не можуть бути від'ємними");
    if (minutes < 0 || minutes > 59)
        throw TimeException(hours, minutes, "Хвилини повинні бути в межах 0..59");
    return hours * 3600L + minutes * 60L;
}