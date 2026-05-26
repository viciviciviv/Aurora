#pragma once

#include "common.h"

#include <vector>

bool loadRooms(std::vector<Room>& rooms);
bool saveRooms(const std::vector<Room>& rooms);
bool loadBookings(std::vector<Booking>& bookings);
bool saveBookings(const std::vector<Booking>& bookings);
void ensureDataDirectory();
