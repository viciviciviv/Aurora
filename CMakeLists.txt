cmake_minimum_required(VERSION 3.20)

project(hotel_booking LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(cmake/FetchDependencies.cmake)

add_library(hotel_core
    src/common.cpp
    src/hotel.cpp
    src/storage.cpp
)

target_include_directories(hotel_core
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(hotel_core
    PUBLIC
        nlohmann_json::nlohmann_json
)

set(IMGUI_DIR ${imgui_SOURCE_DIR})

set(HOTEL_FONT_DIR ${CMAKE_CURRENT_SOURCE_DIR}/assets/fonts)
set(HOTEL_FONT_FILE ${HOTEL_FONT_DIR}/NotoSans-Regular.ttf)
set(HOTEL_ICON_FONT_FILE ${HOTEL_FONT_DIR}/fa-solid-900.ttf)
if(NOT EXISTS ${HOTEL_ICON_FONT_FILE})
    message(STATUS "Downloading Font Awesome Solid (icons)...")
    file(MAKE_DIRECTORY ${HOTEL_FONT_DIR})
    file(DOWNLOAD
        "https://github.com/FortAwesome/Font-Awesome/raw/6.x/webfonts/fa-solid-900.ttf"
        "${HOTEL_ICON_FONT_FILE}"
        STATUS hotel_icon_font_status
        TIMEOUT 120
    )
    list(GET hotel_icon_font_status 0 hotel_icon_font_err)
    if(NOT hotel_icon_font_err EQUAL 0 OR NOT EXISTS ${HOTEL_ICON_FONT_FILE})
        file(REMOVE "${HOTEL_ICON_FONT_FILE}")
        message(WARNING "Font Awesome download failed.")
    endif()
endif()
if(NOT EXISTS ${HOTEL_FONT_FILE})
    message(STATUS "Downloading Noto Sans (Cyrillic support)...")
    file(MAKE_DIRECTORY ${HOTEL_FONT_DIR})
    file(DOWNLOAD
        "https://github.com/googlefonts/noto-fonts/raw/main/hinted/ttf/NotoSans/NotoSans-Regular.ttf"
        "${HOTEL_FONT_FILE}"
        STATUS hotel_font_status
        TIMEOUT 120
    )
    list(GET hotel_font_status 0 hotel_font_err)
    if(NOT hotel_font_err EQUAL 0 OR NOT EXISTS ${HOTEL_FONT_FILE})
        file(REMOVE "${HOTEL_FONT_FILE}")
        message(WARNING "Font download failed; the app will use system fonts.")
    endif()
endif()

add_executable(hotel_booking
    gui/main_imgui.cpp
    gui/hotel_app.cpp
    gui/ui_theme.cpp
    gui/ui_widgets.cpp
    ${IMGUI_DIR}/imgui.cpp
    ${IMGUI_DIR}/imgui_draw.cpp
    ${IMGUI_DIR}/imgui_tables.cpp
    ${IMGUI_DIR}/imgui_widgets.cpp
    ${IMGUI_DIR}/backends/imgui_impl_glfw.cpp
    ${IMGUI_DIR}/backends/imgui_impl_opengl3.cpp
)

target_include_directories(hotel_booking
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
        ${IMGUI_DIR}
        ${IMGUI_DIR}/backends
)

target_link_libraries(hotel_booking
    PRIVATE
        hotel_core
        glfw
)

if(EXISTS ${HOTEL_FONT_FILE})
    file(SIZE ${HOTEL_FONT_FILE} HOTEL_FONT_BYTES)
    if(HOTEL_FONT_BYTES GREATER 10000)
        target_compile_definitions(hotel_booking PRIVATE HOTEL_FONT_PATH="${HOTEL_FONT_FILE}")
    endif()
endif()

if(EXISTS ${HOTEL_ICON_FONT_FILE})
    file(SIZE ${HOTEL_ICON_FONT_FILE} HOTEL_ICON_FONT_BYTES)
    if(HOTEL_ICON_FONT_BYTES GREATER 10000)
        target_compile_definitions(hotel_booking PRIVATE HOTEL_ICON_FONT_PATH="${HOTEL_ICON_FONT_FILE}")
    endif()
endif()

if(APPLE)
    target_compile_definitions(hotel_booking PRIVATE GL_SILENCE_DEPRECATION)
    find_library(COCOA_FRAMEWORK Cocoa REQUIRED)
    find_library(IOKIT_FRAMEWORK IOKit REQUIRED)
    find_library(COREVIDEO_FRAMEWORK CoreVideo REQUIRED)
    find_library(OPENGL_FRAMEWORK OpenGL REQUIRED)
    target_link_libraries(hotel_booking PRIVATE
        ${COCOA_FRAMEWORK}
        ${IOKIT_FRAMEWORK}
        ${COREVIDEO_FRAMEWORK}
        ${OPENGL_FRAMEWORK}
    )
elseif(UNIX)
    find_package(OpenGL REQUIRED)
    target_link_libraries(hotel_booking PRIVATE OpenGL::GL ${CMAKE_DL_LIBS})
endif()

if(WIN32)
    target_link_libraries(hotel_booking PRIVATE opengl32)
endif()

if(MSVC)
    target_compile_options(hotel_core PRIVATE /W4)
    target_compile_options(hotel_booking PRIVATE /W4)
else()
    target_compile_options(hotel_core PRIVATE -Wall -Wextra -Wpedantic)
    target_compile_options(hotel_booking PRIVATE -Wall -Wextra -Wpedantic)
endif()
