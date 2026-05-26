#include "storage.h"

#include <filesystem>
#include <fstream>
#include <vector>

#include <nlohmann/json.hpp>

namespace {

using json = nlohmann::json;

std::filesystem::path dataDirectory() {
    return std::filesystem::path("data");
}

std::filesystem::path roomsPath() {
    return dataDirectory() / "rooms.json";
}

std::filesystem::path bookingsPath() {
    return dataDirectory() / "bookings.json";
}

json dateToJson(const Date& date) {
    return json{{"year", date.year}, {"month", date.month}, {"day", date.day}};
}

Date dateFromJson(const json& value) {
    Date date;
    date.year = value.at("year").get<int>();
    date.month = value.at("month").get<int>();
    date.day = value.at("day").get<int>();
    return date;
}

json roomToJson(const Room& room) {
    return json{{"id", room.id},
                {"type", room.type},
                {"price", room.price},
                {"description", room.description}};
}

Room roomFromJson(const json& value) {
    Room room;
    room.id = value.at("id").get<int>();
    room.type = value.at("type").get<std::string>();
    room.price = value.at("price").get<double>();
    room.description = value.at("description").get<std::string>();
    return room;
}

json bookingToJson(const Booking& booking) {
    return json{{"id", booking.id},
                {"roomId", booking.roomId},
                {"checkIn", dateToJson(booking.checkIn)},
                {"checkOut", dateToJson(booking.checkOut)},
                {"client", booking.client}};
}

Booking bookingFromJson(const json& value) {
    Booking booking;
    booking.id = value.at("id").get<int>();
    booking.roomId = value.at("roomId").get<int>();
    booking.checkIn = dateFromJson(value.at("checkIn"));
    booking.checkOut = dateFromJson(value.at("checkOut"));
    booking.client = value.at("client").get<std::string>();
    return booking;
}

std::vector<Room> defaultRooms() {
    return {
        {1, "SINGLE", 3500.0, "Компактный одноместный с видом на город"},
        {2, "SINGLE", 3800.0, "Одноместный с рабочим столом"},
        {3, "DOUBLE", 5200.0, "Двухместный с кроватью queen-size"},
        {4, "DOUBLE", 5600.0, "Двухместный с балконом"},
        {5, "SUITE", 9800.0, "Люкс с гостиной зоной и премиум-удобствами"},
    };
}

}  // namespace

void ensureDataDirectory() {
    std::error_code ec;
    std::filesystem::create_directories(dataDirectory(), ec);
}

bool loadRooms(std::vector<Room>& rooms) {
    ensureDataDirectory();
    const std::filesystem::path path = roomsPath();
    if (!std::filesystem::exists(path)) {
        rooms = defaultRooms();
        return saveRooms(rooms);
    }

    std::ifstream file(path);
    if (!file) {
        return false;
    }

    json document;
    try {
        file >> document;
        rooms.clear();
        for (const json& item : document.at("rooms")) {
            rooms.push_back(roomFromJson(item));
        }
    } catch (const json::exception&) {
        rooms = defaultRooms();
        return saveRooms(rooms);
    }
    return true;
}

bool saveRooms(const std::vector<Room>& rooms) {
    ensureDataDirectory();
    json document;
    document["rooms"] = json::array();
    for (const Room& room : rooms) {
        document["rooms"].push_back(roomToJson(room));
    }

    std::ofstream file(roomsPath());
    if (!file) {
        return false;
    }
    file << document.dump(2);
    return true;
}

bool loadBookings(std::vector<Booking>& bookings) {
    ensureDataDirectory();
    const std::filesystem::path path = bookingsPath();
    if (!std::filesystem::exists(path)) {
        bookings.clear();
        return saveBookings(bookings);
    }

    std::ifstream file(path);
    if (!file) {
        return false;
    }

    json document;
    try {
        file >> document;
        bookings.clear();
        for (const json& item : document.at("bookings")) {
            bookings.push_back(bookingFromJson(item));
        }
    } catch (const json::exception&) {
        bookings.clear();
        return saveBookings(bookings);
    }
    return true;
}

bool saveBookings(const std::vector<Booking>& bookings) {
    ensureDataDirectory();
    json document;
    document["bookings"] = json::array();
    for (const Booking& booking : bookings) {
        document["bookings"].push_back(bookingToJson(booking));
    }

    std::ofstream file(bookingsPath());
    if (!file) {
        return false;
    }
    file << document.dump(2);
    return true;
}
