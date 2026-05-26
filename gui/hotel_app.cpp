#include "hotel_app.h"
#include "icons/app_icons.h"
#include "ui_theme.h"
#include "ui_widgets.h"

#include <cstdio>
#include <cstring>
#include <optional>

#include <GLFW/glfw3.h>
#include "imgui.h"

namespace {

constexpr ImGuiTableFlags kTableFlags = ImGuiTableFlags_RowBg | ImGuiTableFlags_Borders |
                                        ImGuiTableFlags_Resizable | ImGuiTableFlags_ScrollY;

void formatDate(char* buffer, size_t size, const Date& date) {
    std::snprintf(buffer, size, "%d-%02d-%02d", date.year, date.month, date.day);
}

}  // namespace

bool HotelApp::init() {
    reloadData();
    setStatus("Добро пожаловать! Данные загружены — приятной работы.");
    return true;
}

void HotelApp::shutdown() {
    if (dirty_) {
        persistData();
    }
}

void HotelApp::reloadData() {
    loadRooms(rooms_);
    loadBookings(bookings_);
}

bool HotelApp::persistData() {
    if (!saveRooms(rooms_) || !saveBookings(bookings_)) {
        setStatus("Не удалось сохранить файлы данных.", true);
        return false;
    }
    dirty_ = false;
    setStatus("Все изменения сохранены в папку data/.");
    return true;
}

void HotelApp::setStatus(const std::string& message, bool isError) {
    status_ = message;
    statusError_ = isError;
}

bool HotelApp::readDateFromBuffer(const char* buffer, Date& outDate, std::string& error) const {
    outDate = parseDate(buffer);
    if (!validateDate(outDate)) {
        error = "Неверная дата. Формат: ГГГГ-ММ-ДД.";
        return false;
    }
    return true;
}

void HotelApp::drawDateField(const char* label, char* buffer, size_t bufferSize) {
    ImGui::PushID(label);
    ImGui::AlignTextToFramePadding();
    ImGui::TextUnformatted(label);
    ImGui::SameLine(140.0f);
    ImGui::SetNextItemWidth(180.0f);
    ImGui::InputText("##date", buffer, bufferSize);
    ImGui::PopID();
}

void HotelApp::drawRoomsTable(const std::vector<Room>& rooms, bool showDescription) {
    if (rooms.empty()) {
        ImGui::TextWrapped("Нет номеров для отображения.");
        return;
    }

    const int columns = showDescription ? 4 : 3;
    if (ImGui::BeginTable("rooms", columns, kTableFlags, ImVec2(0.0f, 300.0f))) {
        ImGui::TableSetupColumn("№", ImGuiTableColumnFlags_WidthFixed, 48.0f);
        ImGui::TableSetupColumn("Тип", ImGuiTableColumnFlags_WidthFixed, 110.0f);
        ImGui::TableSetupColumn("Цена, ₽", ImGuiTableColumnFlags_WidthFixed, 120.0f);
        if (showDescription) {
            ImGui::TableSetupColumn("Описание");
        }
        ImGui::TableHeadersRow();

        for (const Room& room : rooms) {
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            ImGui::Text("%d", room.id);
            ImGui::TableNextColumn();
            ImGui::PushStyleColor(ImGuiCol_Text, ui::roomTypeColor(room.type.c_str()));
            ImGui::Text("%s", ui::roomTypeLabel(room.type.c_str()));
            ImGui::PopStyleColor();
            ImGui::TableNextColumn();
            ImGui::Text("%.2f", room.price);
            if (showDescription) {
                ImGui::TableNextColumn();
                ImGui::TextWrapped("%s", room.description.c_str());
            }
        }
        ImGui::EndTable();
    }
}

void HotelApp::drawBookingsTable() {
    if (bookings_.empty()) {
        ImGui::TextWrapped("Нет активных бронирований.");
        return;
    }

    if (ImGui::BeginTable("bookings", 5, kTableFlags, ImVec2(0.0f, 320.0f))) {
        ImGui::TableSetupColumn("№", ImGuiTableColumnFlags_WidthFixed, 48.0f);
        ImGui::TableSetupColumn("Номер", ImGuiTableColumnFlags_WidthFixed, 64.0f);
        ImGui::TableSetupColumn("Гость");
        ImGui::TableSetupColumn("Заезд", ImGuiTableColumnFlags_WidthFixed, 110.0f);
        ImGui::TableSetupColumn("Выезд", ImGuiTableColumnFlags_WidthFixed, 110.0f);
        ImGui::TableHeadersRow();

        for (const Booking& booking : bookings_) {
            char checkIn[16];
            char checkOut[16];
            formatDate(checkIn, sizeof(checkIn), booking.checkIn);
            formatDate(checkOut, sizeof(checkOut), booking.checkOut);

            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            ImGui::Text("%d", booking.id);
            ImGui::TableNextColumn();
            ImGui::Text("%d", booking.roomId);
            ImGui::TableNextColumn();
            ImGui::Text("%s", booking.client.c_str());
            ImGui::TableNextColumn();
            ImGui::Text("%s", checkIn);
            ImGui::TableNextColumn();
            ImGui::Text("%s", checkOut);
        }
        ImGui::EndTable();
    }
}

void HotelApp::renderHeader(GLFWwindow* window) {
    const ui::Palette& p = ui::palette();
    ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(p.bgPanel.x, p.bgPanel.y, p.bgPanel.z, 0.88f));
    ImGui::BeginChild("header", ImVec2(0.0f, 78.0f), true, ImGuiWindowFlags_NoScrollbar);
    ui::drawHeaderGradientBar(4.0f);

    ImGui::SetCursorPos(ImVec2(18.0f, 22.0f));
    ImGui::PushStyleColor(ImGuiCol_Text, p.accentGold);
    ImGui::Text("Отель Aurora");
    ImGui::PopStyleColor();
    ImGui::SameLine();
    ImGui::SetCursorPosY(26.0f);
    ImGui::PushStyleColor(ImGuiCol_Text, p.textSoft);
    ImGui::Text("  —  система бронирования номеров");
    ImGui::PopStyleColor();

    const float buttonWidth = 124.0f;
    ImGui::SetCursorPos(ImVec2(ImGui::GetWindowWidth() - buttonWidth * 2.0f - 28.0f, 20.0f));

    if (ui::drawSecondaryButton("Сохранить", ImVec2(buttonWidth, 36.0f))) {
        persistData();
    }
    ImGui::SameLine();
    if (ui::drawPrimaryButton("Выход", ImVec2(buttonWidth, 36.0f))) {
        showExitModal_ = true;
        ImGui::OpenPopup("Подтверждение выхода");
    }

    if (dirty_) {
        ImGui::SameLine();
        ImGui::SetCursorPosY(30.0f);
        ImGui::TextColored(p.accentGold, "%s  есть несохранённые изменения", app_icons::unsavedMark);
    }

    ImGui::EndChild();
    ImGui::PopStyleColor();

    if (showExitModal_ &&
        ImGui::BeginPopupModal("Подтверждение выхода", nullptr, ImGuiWindowFlags_AlwaysAutoResize)) {
        ImGui::Text("Сохранить изменения и закрыть приложение?");
        ImGui::Separator();
        if (ui::drawPrimaryButton("Сохранить и выйти", ImVec2(160.0f, 0.0f))) {
            persistData();
            showExitModal_ = false;
            ImGui::CloseCurrentPopup();
            glfwSetWindowShouldClose(window, GLFW_TRUE);
        }
        ImGui::SameLine();
        if (ui::drawSecondaryButton("Выйти без сохранения", ImVec2(180.0f, 0.0f))) {
            showExitModal_ = false;
            ImGui::CloseCurrentPopup();
            glfwSetWindowShouldClose(window, GLFW_TRUE);
        }
        ImGui::SameLine();
        if (ImGui::Button("Отмена", ImVec2(100.0f, 0.0f))) {
            showExitModal_ = false;
            ImGui::CloseCurrentPopup();
        }
        ImGui::EndPopup();
    }
}

void HotelApp::renderSidebar() {
    const ui::Palette& p = ui::palette();
    ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(p.bgPanel.x, p.bgPanel.y, p.bgPanel.z, 0.94f));
    ImGui::BeginChild("sidebar", ImVec2(248.0f, 0.0f), true);

    ImGui::PushStyleColor(ImGuiCol_Text, p.accentRose);
    ImGui::Text("МЕНЮ");
    ImGui::PopStyleColor();
    ImGui::Spacing();

    const float navWidth = -1.0f;
    if (ui::drawNavButton("Главная", app_icons::navHome, page_ == AppPage::Dashboard, navWidth)) {
        page_ = AppPage::Dashboard;
    }
    if (ui::drawNavButton("Номера", app_icons::navRooms, page_ == AppPage::Rooms, navWidth)) {
        page_ = AppPage::Rooms;
    }
    if (ui::drawNavButton("Свободные", app_icons::navSearch, page_ == AppPage::Search, navWidth)) {
        page_ = AppPage::Search;
    }
    if (ui::drawNavButton("Бронь", app_icons::navBook, page_ == AppPage::Book, navWidth)) {
        page_ = AppPage::Book;
    }
    if (ui::drawNavButton("Бронирования", app_icons::navBookings, page_ == AppPage::Bookings,
                          navWidth)) {
        page_ = AppPage::Bookings;
    }
    if (ui::drawNavButton("Счёт", app_icons::navInvoice, page_ == AppPage::Invoice, navWidth)) {
        page_ = AppPage::Invoice;
    }

    ImGui::Spacing();
    ImGui::Separator();
    ImGui::Spacing();
    ui::drawInfoPanel("Сейчас в отеле",
                      "Номеров в каталоге и активных броней — в цифрах ниже.",
                      p.accentTeal);
    ImGui::Spacing();
    ImGui::PushStyleColor(ImGuiCol_Text, p.accentTeal);
    ImGui::BulletText("Номеров: %zu", rooms_.size());
    ImGui::BulletText("Броней: %zu", bookings_.size());
    ImGui::PopStyleColor();

    ImGui::EndChild();
    ImGui::PopStyleColor();
}

void HotelApp::renderDashboard() {
    const ui::Palette& p = ui::palette();

    ui::drawHeroBanner(
        "Добро пожаловать в отель Aurora!",
        "Уютный и яркий интерфейс для бронирования: выберите номер, даты заезда "
        "и оформите бронь за пару кликов. Мы рады помочь сделать ваш отдых комфортным.",
        app_icons::welcome);

    ImGui::Spacing();
    ui::drawSectionTitle("Панель обзора", "Ключевые показатели и быстрые действия");

    const float cardWidth = (ImGui::GetContentRegionAvail().x - 24.0f) / 3.0f;
    char roomsCount[32];
    char bookingsCount[32];
    std::snprintf(roomsCount, sizeof(roomsCount), "%zu", rooms_.size());
    std::snprintf(bookingsCount, sizeof(bookingsCount), "%zu", bookings_.size());

    ui::drawStatCard("rooms_stat", "Номеров в каталоге", roomsCount, app_icons::statRooms,
                     p.accentTeal, cardWidth);
    ImGui::SameLine();
    ui::drawStatCard("book_stat", "Активных броней", bookingsCount, app_icons::statBookings,
                     p.accentRose, cardWidth);
    ImGui::SameLine();
    ui::drawStatCard("save_stat", "Статус данных", dirty_ ? "Изменено" : "Сохранено",
                     dirty_ ? app_icons::statPending : app_icons::statSaved,
                     dirty_ ? p.accentGold : p.accentTeal, cardWidth);

    ImGui::Spacing();
    ui::drawSectionTitle("Быстрый старт", nullptr);

    const float actionWidth = (ImGui::GetContentRegionAvail().x - 16.0f) / 2.0f;
    char searchAction[96];
    std::snprintf(searchAction, sizeof(searchAction), "%s  Найти свободные номера",
                  app_icons::navSearch);
    if (ui::drawPrimaryButton(searchAction, ImVec2(actionWidth, 44.0f))) {
        page_ = AppPage::Search;
    }
    ImGui::SameLine();
    char bookAction[96];
    std::snprintf(bookAction, sizeof(bookAction), "%s  Создать бронь", app_icons::navBook);
    if (ui::drawSecondaryButton(bookAction, ImVec2(actionWidth, 44.0f))) {
        page_ = AppPage::Book;
    }

    ImGui::Spacing();
    ui::drawInfoPanel(
        "Подсказка",
        "Все данные хранятся в папке data/. Нажмите «Сохранить» в шапке, чтобы записать "
        "изменения в JSON. Счета сохраняются в data/ как invoice_<номер>.txt в рублях.",
        p.accentViolet);
}

void HotelApp::renderRoomsPage() {
    ui::drawSectionTitle("Каталог номеров",
                         "Одноместные, двухместные и люкс — цены указаны в рублях");
    if (ui::drawSecondaryButton("Обновить список", ImVec2(160.0f, 36.0f))) {
        reloadData();
        setStatus("Список номеров обновлён.");
    }

    ImGui::Spacing();
    drawRoomsTable(rooms_, true);
}

void HotelApp::renderSearchPage() {
    ui::drawSectionTitle("Поиск свободных номеров", "Укажите даты заезда и выезда (ГГГГ-ММ-ДД)");

    ImGui::BeginChild("search_form", ImVec2(460.0f, 150.0f), true);
    drawDateField("Заезд", searchCheckIn_, sizeof(searchCheckIn_));
    drawDateField("Выезд", searchCheckOut_, sizeof(searchCheckOut_));
    ImGui::Spacing();
    if (ui::drawPrimaryButton("Найти", ImVec2(140.0f, 38.0f))) {
        Date checkIn;
        Date checkOut;
        std::string error;
        if (!readDateFromBuffer(searchCheckIn_, checkIn, error) ||
            !readDateFromBuffer(searchCheckOut_, checkOut, error)) {
            setStatus(error, true);
        } else if (dateToDays(checkOut) <= dateToDays(checkIn)) {
            setStatus("Дата выезда должна быть позже даты заезда.", true);
        } else {
            searchResults_ = findAvailable(rooms_, bookings_, checkIn, checkOut);
            setStatus("Найдено свободных номеров: " + std::to_string(searchResults_.size()) + ".");
        }
    }
    ImGui::EndChild();

    ImGui::Spacing();
    ui::drawSectionTitle("Результаты", nullptr);
    drawRoomsTable(searchResults_, true);
}

void HotelApp::renderBookPage() {
    ui::drawHeroBanner("Новая бронь", "Заполните форму — мы проверим даты и доступность номера.",
                       app_icons::bookHero);
    ImGui::Spacing();

    ImGui::BeginChild("book_form", ImVec2(520.0f, 280.0f), true);

    ImGui::AlignTextToFramePadding();
    ImGui::TextUnformatted("№ номера");
    ImGui::SameLine(140.0f);
    ImGui::SetNextItemWidth(120.0f);
    ImGui::InputInt("##room_id", &bookRoomId_, 1, 1);
    if (bookRoomId_ < 1) {
        bookRoomId_ = 1;
    }

    drawDateField("Заезд", bookCheckIn_, sizeof(bookCheckIn_));
    drawDateField("Выезд", bookCheckOut_, sizeof(bookCheckOut_));

    ImGui::AlignTextToFramePadding();
    ImGui::TextUnformatted("Гость");
    ImGui::SameLine(140.0f);
    ImGui::SetNextItemWidth(280.0f);
    ImGui::InputText("##client", bookClient_, sizeof(bookClient_));

    ImGui::Spacing();
    if (ui::drawPrimaryButton("Подтвердить бронь", ImVec2(200.0f, 40.0f))) {
        Date checkIn;
        Date checkOut;
        std::string error;
        if (!readDateFromBuffer(bookCheckIn_, checkIn, error) ||
            !readDateFromBuffer(bookCheckOut_, checkOut, error)) {
            setStatus(error, true);
        } else if (std::strlen(bookClient_) == 0) {
            setStatus("Введите имя гостя.", true);
        } else if (createBooking(bookings_, rooms_, bookRoomId_, checkIn, checkOut, bookClient_, error)) {
            dirty_ = true;
            std::memset(bookClient_, 0, sizeof(bookClient_));
            setStatus("Бронь №" + std::to_string(bookings_.back().id) + " успешно создана.");
        } else {
            setStatus(error, true);
        }
    }

    ImGui::EndChild();
}

void HotelApp::renderBookingsPage() {
    ui::drawSectionTitle("Бронирования", "Список активных записей");

    drawBookingsTable();

    ImGui::Spacing();
    ui::drawSectionTitle("Отмена брони", "Укажите номер бронирования");

    ImGui::AlignTextToFramePadding();
    ImGui::TextUnformatted("№ брони");
    ImGui::SameLine(140.0f);
    ImGui::SetNextItemWidth(120.0f);
    ImGui::InputInt("##cancel_id", &cancelBookingId_, 1, 1);
    if (cancelBookingId_ < 1) {
        cancelBookingId_ = 1;
    }
    ImGui::SameLine();
    if (ui::drawPrimaryButton("Отменить", ImVec2(130.0f, 36.0f))) {
        std::string error;
        if (cancelBooking(bookings_, cancelBookingId_, error)) {
            dirty_ = true;
            setStatus("Бронирование отменено.");
        } else {
            setStatus(error, true);
        }
    }
}

void HotelApp::renderInvoicePage() {
    ui::drawHeroBanner("Счёт на оплату", "Сформируйте текстовый счёт для гостя в папке data/.",
                       app_icons::invoiceHero);
    ImGui::Spacing();

    ImGui::BeginChild("invoice_form", ImVec2(460.0f, 130.0f), true);
    ImGui::AlignTextToFramePadding();
    ImGui::TextUnformatted("№ брони");
    ImGui::SameLine(140.0f);
    ImGui::SetNextItemWidth(120.0f);
    ImGui::InputInt("##invoice_id", &invoiceBookingId_, 1, 1);
    if (invoiceBookingId_ < 1) {
        invoiceBookingId_ = 1;
    }
    ImGui::Spacing();
    if (ui::drawPrimaryButton("Сформировать счёт", ImVec2(200.0f, 40.0f))) {
        const std::optional<Booking> booking = findBookingById(bookings_, invoiceBookingId_);
        if (!booking) {
            setStatus("Бронирование не найдено.", true);
        } else {
            std::string path;
            std::string error;
            if (generateInvoice(rooms_, *booking, path, error)) {
                setStatus("Счёт сохранён: " + path);
            } else {
                setStatus(error, true);
            }
        }
    }
    ImGui::EndChild();

    ImGui::Spacing();
    ui::drawInfoPanel("Формат счёта",
                      "Файл data/invoice_<номер>.txt: гость, номер, даты, ночи и сумма в рублях.",
                      ui::palette().accentGold);
}

void HotelApp::renderContent() {
    ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(ui::palette().bgDeep.x + 0.02f,
                                                   ui::palette().bgDeep.y,
                                                   ui::palette().bgDeep.z + 0.04f, 0.55f));
    ImGui::BeginChild("content", ImVec2(0.0f, 0.0f), true);

    switch (page_) {
        case AppPage::Dashboard:
            renderDashboard();
            break;
        case AppPage::Rooms:
            renderRoomsPage();
            break;
        case AppPage::Search:
            renderSearchPage();
            break;
        case AppPage::Book:
            renderBookPage();
            break;
        case AppPage::Bookings:
            renderBookingsPage();
            break;
        case AppPage::Invoice:
            renderInvoicePage();
            break;
    }

    ImGui::EndChild();
    ImGui::PopStyleColor();
}

void HotelApp::renderStatusBar() {
    const ui::Palette& p = ui::palette();
    ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(p.bgPanel.x, p.bgPanel.y, p.bgPanel.z, 0.95f));
    ImGui::BeginChild("statusbar", ImVec2(0.0f, 34.0f), true);
    if (statusError_) {
        ImGui::TextColored(p.accentCoral, "%s  %s", app_icons::statusError, status_.c_str());
    } else {
        ImGui::TextColored(p.accentTeal, "%s  %s", app_icons::statusOk, status_.c_str());
    }
    ImGui::EndChild();
    ImGui::PopStyleColor();
}

void HotelApp::render(GLFWwindow* window) {
    const ImVec2 size = ImGui::GetIO().DisplaySize;
    ImGui::SetNextWindowPos(ImVec2(0.0f, 0.0f));
    ImGui::SetNextWindowSize(size);

    ImGuiWindowFlags rootFlags = ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove |
                                 ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoSavedSettings |
                                 ImGuiWindowFlags_NoBringToFrontOnFocus | ImGuiWindowFlags_NoNavFocus;

    ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
    ImGui::Begin("Root", nullptr, rootFlags);
    ImGui::PopStyleVar(2);

    renderHeader(window);

    ImGui::BeginChild("body", ImVec2(0.0f, -40.0f), false);
    renderSidebar();
    ImGui::SameLine();
    renderContent();
    ImGui::EndChild();

    renderStatusBar();

    ImGui::End();
}
