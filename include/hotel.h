#pragma once

#include "common.h"

#include <optional>
#include <string>
#include <vector>

std::vector<Room> findAvailable(const std::vector<Room>& rooms,
                                const std::vector<Booking>& bookings,
                                Date checkIn,
                                Date checkOut);

bool createBooking(std::vector<Booking>& bookings,
                   const std::vector<Room>& rooms,
                   int roomId,
                   Date checkIn,
                   Date checkOut,
                   const std::string& client,
                   std::string& errorMessage);

bool cancelBooking(std::vector<Booking>& bookings, int bookingId, std::string& errorMessage);

bool generateInvoice(const std::vector<Room>& rooms,
                     const Booking& booking,
                     std::string& outputPath,
                     std::string& errorMessage);

int getNextBookingId(const std::vector<Booking>& bookings);
std::optional<Room> findRoomById(const std::vector<Room>& rooms, int id);
std::optional<Booking> findBookingById(const std::vector<Booking>& bookings, int id);
