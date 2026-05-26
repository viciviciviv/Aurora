#include "common.h"

#include <sstream>

namespace {

bool isLeapYear(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

int daysInMonth(int year, int month) {
    static const int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (month < 1 || month > 12) {
        return 0;
    }
    if (month == 2 && isLeapYear(year)) {
        return 29;
    }
    return days[month - 1];
}

}  // namespace

Date parseDate(const std::string& text) {
    Date date{};
    std::istringstream stream(text);
    char sep1 = 0;
    char sep2 = 0;
    if (!(stream >> date.year >> sep1 >> date.month >> sep2 >> date.day) || sep1 != '-' ||
        sep2 != '-') {
        return {};
    }
    std::string leftover;
    if (stream >> leftover) {
        return {};
    }
    return date;
}

bool validateDate(const Date& date) {
    if (date.year < 1 || date.month < 1 || date.month > 12 || date.day < 1) {
        return false;
    }
    return date.day <= daysInMonth(date.year, date.month);
}

int dateToDays(const Date& date) {
    int days = 0;
    for (int year = 1970; year < date.year; ++year) {
        days += isLeapYear(year) ? 366 : 365;
    }
    for (int month = 1; month < date.month; ++month) {
        days += daysInMonth(date.year, month);
    }
    days += date.day - 1;
    return days;
}

bool dateOverlap(Date a1, Date a2, Date b1, Date b2) {
    const int startA = dateToDays(a1);
    const int endA = dateToDays(a2);
    const int startB = dateToDays(b1);
    const int endB = dateToDays(b2);
    return startA < endB && startB < endA;
}

std::ostream& operator<<(std::ostream& os, const Date& date) {
    os << date.year << '-' << date.month << '-' << date.day;
    return os;
}
