#include "hotel.h"

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <sstream>

namespace {

bool isValidStay(Date checkIn, Date checkOut) {
    return validateDate(checkIn) && validateDate(checkOut) &&
           dateToDays(checkOut) > dateToDays(checkIn);
}

bool isRoomBooked(const std::vector<Booking>& bookings, int roomId, Date checkIn, Date checkOut) {
    for (const Booking& booking : bookings) {
        if (booking.roomId == roomId &&
            dateOverlap(checkIn, checkOut, booking.checkIn, booking.checkOut)) {
            return true;
        }
    }
    return false;
}

const char* roomTypeNameRu(const std::string& type) {
    if (type == "SUITE") {
        return "Люкс";
    }
    if (type == "DOUBLE") {
        return "Двухместный";
    }
    if (type == "SINGLE") {
        return "Одноместный";
    }
    return type.c_str();
}

}  // namespace

std::vector<Room> findAvailable(const std::vector<Room>& rooms,
                                const std::vector<Booking>& bookings,
                                Date checkIn,
                                Date checkOut) {
    std::vector<Room> available;
    if (!isValidStay(checkIn, checkOut)) {
        return available;
    }

    for (const Room& room : rooms) {
        if (!isRoomBooked(bookings, room.id, checkIn, checkOut)) {
            available.push_back(room);
        }
    }
    return available;
}

bool createBooking(std::vector<Booking>& bookings,
                   const std::vector<Room>& rooms,
                   int roomId,
                   Date checkIn,
                   Date checkOut,
                   const std::string& client,
                   std::string& errorMessage) {
    if (client.empty()) {
        errorMessage = "Укажите имя гостя.";
        return false;
    }
    if (!isValidStay(checkIn, checkOut)) {
        errorMessage = "Некорректные даты: выезд должен быть позже заезда.";
        return false;
    }

    const std::optional<Room> room = findRoomById(rooms, roomId);
    if (!room) {
        errorMessage = "Номер не найден.";
        return false;
    }
    if (isRoomBooked(bookings, roomId, checkIn, checkOut)) {
        errorMessage = "Номер занят на выбранные даты.";
        return false;
    }

    Booking booking;
    booking.id = getNextBookingId(bookings);
    booking.roomId = roomId;
    booking.checkIn = checkIn;
    booking.checkOut = checkOut;
    booking.client = client;
    bookings.push_back(booking);
    return true;
}

bool cancelBooking(std::vector<Booking>& bookings, int bookingId, std::string& errorMessage) {
    const auto it =
        std::find_if(bookings.begin(), bookings.end(),
                     [bookingId](const Booking& booking) { return booking.id == bookingId; });
    if (it == bookings.end()) {
        errorMessage = "Бронирование не найдено.";
        return false;
    }
    bookings.erase(it);
    return true;
}

bool generateInvoice(const std::vector<Room>& rooms,
                     const Booking& booking,
                     std::string& outputPath,
                     std::string& errorMessage) {
    const std::optional<Room> room = findRoomById(rooms, booking.roomId);
    if (!room) {
        errorMessage = "Номер для бронирования не найден.";
        return false;
    }
    if (!isValidStay(booking.checkIn, booking.checkOut)) {
        errorMessage = "Даты бронирования некорректны.";
        return false;
    }

    const int nights = dateToDays(booking.checkOut) - dateToDays(booking.checkIn);
    const double total = nights * room->price;

    std::filesystem::path dataDir("data");
    std::error_code ec;
    std::filesystem::create_directories(dataDir, ec);

    std::ostringstream fileName;
    fileName << "invoice_" << booking.id << ".txt";
    const std::filesystem::path path = dataDir / fileName.str();

    std::ofstream file(path);
    if (!file) {
        errorMessage = "Не удалось сохранить файл счёта.";
        return false;
    }

    file << "Счёт за проживание\n";
    file << "==================\n";
    file << "№ брони: " << booking.id << '\n';
    file << "Гость: " << booking.client << '\n';
    file << "№ номера: " << room->id << '\n';
    file << "Тип номера: " << roomTypeNameRu(room->type) << '\n';
    file << "Описание: " << room->description << '\n';
    file << "Заезд: " << booking.checkIn << '\n';
    file << "Выезд: " << booking.checkOut << '\n';
    file << "Ночей: " << nights << '\n';
    file << std::fixed << std::setprecision(2);
    file << "Цена за ночь: " << room->price << " руб.\n";
    file << "Итого: " << total << " руб.\n";

    outputPath = path.string();
    return true;
}

int getNextBookingId(const std::vector<Booking>& bookings) {
    int maxId = 0;
    for (const Booking& booking : bookings) {
        if (booking.id > maxId) {
            maxId = booking.id;
        }
    }
    return maxId + 1;
}

std::optional<Room> findRoomById(const std::vector<Room>& rooms, int id) {
    for (const Room& room : rooms) {
        if (room.id == id) {
            return room;
        }
    }
    return std::nullopt;
}

std::optional<Booking> findBookingById(const std::vector<Booking>& bookings, int id) {
    for (const Booking& booking : bookings) {
        if (booking.id == id) {
            return booking;
        }
    }
    return std::nullopt;
}
