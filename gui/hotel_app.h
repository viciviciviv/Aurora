#pragma once

#include "common.h"
#include "hotel.h"
#include "storage.h"

#include <string>
#include <vector>

struct GLFWwindow;

enum class AppPage { Dashboard, Rooms, Search, Book, Bookings, Invoice };

class HotelApp {
public:
    bool init();
    void shutdown();
    void render(GLFWwindow* window);

private:
    void reloadData();
    bool persistData();
    void setStatus(const std::string& message, bool isError = false);

    void renderHeader(GLFWwindow* window);
    void renderSidebar();
    void renderContent();
    void renderStatusBar();

    void renderDashboard();
    void renderRoomsPage();
    void renderSearchPage();
    void renderBookPage();
    void renderBookingsPage();
    void renderInvoicePage();

    bool readDateFromBuffer(const char* buffer, Date& outDate, std::string& error) const;
    void drawDateField(const char* label, char* buffer, size_t bufferSize);
    void drawRoomsTable(const std::vector<Room>& rooms, bool showDescription);
    void drawBookingsTable();

    std::vector<Room> rooms_;
    std::vector<Booking> bookings_;
    std::vector<Room> searchResults_;

    AppPage page_ = AppPage::Dashboard;
    std::string status_;
    bool statusError_ = false;
    bool dirty_ = false;

    char searchCheckIn_[16] = "2026-06-01";
    char searchCheckOut_[16] = "2026-06-05";

    int bookRoomId_ = 1;
    char bookCheckIn_[16] = "2026-06-01";
    char bookCheckOut_[16] = "2026-06-03";
    char bookClient_[128] = "";

    int cancelBookingId_ = 1;
    int invoiceBookingId_ = 1;

    bool showExitModal_ = false;
};
