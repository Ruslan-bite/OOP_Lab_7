#pragma once
#include "Exceptions.h"

using namespace std;

// Без специфікації виключень
long ToSeconds(int hours, int minutes);

// Специфікацією throw()
long ToSecondsNoThrow(int hours, int minutes) throw();

// Конкретна специфікація зі стандартним виключенням
long ToSecondsStd(int hours, int minutes) throw(invalid_argument);

// Cпецифікація з власними виключеннями
long ToSecondsEmpty(int hours, int minutes) throw(EmptyException);
long ToSecondsParam(int hours, int minutes) throw(ParamException);
long ToSecondsDerived(int hours, int minutes) throw(TimeException);