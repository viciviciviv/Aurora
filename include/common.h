#pragma once

#include <iostream>
#include <string>

struct Date {
    int year = 0;
    int month = 0;
    int day = 0;
};

struct Room {
    int id = 0;
    std::string type;
    double price = 0.0;
    std::string description;
};

struct Booking {
    int id = 0;
    int roomId = 0;
    Date checkIn;
    Date checkOut;
    std::string client;
};

Date parseDate(const std::string& text);
bool validateDate(const Date& date);
int dateToDays(const Date& date);
bool dateOverlap(Date a1, Date a2, Date b1, Date b2);
std::ostream& operator<<(std::ostream& os, const Date& date);
