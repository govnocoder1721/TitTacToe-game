cmake_minimum_required(VERSION 3.28)
project(app)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(WIN32)
        list(APPEND CMAKE_PREFIX_PATH "C:/Qt/6.9.1/msvc2022_64/lib/cmake")
elseif(UNIX)
        list(APPEND CMAKE_PREFIX_PATH "/usr/local/lib/cmake/Qt6")
endif()

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets UiTools)

add_executable(${PROJECT_NAME}
        src/main.cpp
)

add_library(
        widget
        STATIC
        src/widget/widget.cpp
        include/widget/widget.h
        src/widget/widget.ui
)

add_library(game INTERFACE)

if(WIN32)
        add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E make_directory
                "$<TARGET_FILE_DIR:${PROJECT_NAME}>/platforms"
                COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "C:/Qt/6.9.1/msvc2022_64/plugins/platforms/qwindows.dll"
                "$<TARGET_FILE_DIR:${PROJECT_NAME}>/platforms"  
        )
endif()

target_link_libraries(${PROJECT_NAME}
        Qt::Core
        Qt::Gui
        Qt::Widgets
        Qt::UiTools
        widget
)

target_link_libraries(widget
        Qt::Core
        Qt::Gui
        Qt::Widgets
        Qt::UiTools
        game
)


if (WIN32)
    set(QT_BIN_DIR "C:/Qt/6.9.1/msvc2022_64/bin")
    foreach(lib Core Gui Widgets UiTools)
        add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${QT_BIN_DIR}/Qt6${lib}.dll"
                "$<TARGET_FILE_DIR:${PROJECT_NAME}>"
        )
    endforeach()
    foreach(lib Core Gui Widgets UiTools)
        add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${QT_BIN_DIR}/Qt6${lib}d.dll"
                "$<TARGET_FILE_DIR:${PROJECT_NAME}>"
        )
    endforeach()
endif()

target_include_directories(widget PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include/widget
)

target_include_directories(${PROJECT_NAME} PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include/widget
)

target_include_directories(game INTERFACE
        ${CMAKE_CURRENT_SOURCE_DIR}/include/game
)

add_custom_target(run
    COMMAND $<TARGET_FILE:${PROJECT_NAME}>
    DEPENDS ${PROJECT_NAME}
    WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
)