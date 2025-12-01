cmake_minimum_required(VERSION 3.20)

project(gui_codecoach LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 6.4.0 REQUIRED COMPONENTS Widgets Network)

add_executable(gui_codecoach
        main.cpp
        MainWindow.h
        MainWindow.cpp

        dto/ProblemSummary.h
        dto/ProblemDetail.h
        dto/RunResults.h

        viewmodels/ProblemViewModel.h
        viewmodels/ProblemViewModel.cpp

        components/ProblemListWidget.h
        components/ProblemListWidget.cpp
        components/ProblemDetailWidget.h
        components/ProblemDetailWidget.cpp
        components/CodeEditorWidget.h
        components/CodeEditorWidget.cpp
        components/RunResultsWidget.h
        components/RunResultsWidget.cpp
        components/CoachFeedbackWidget.h
        components/CoachFeedbackWidget.cpp
        services/ApiClient.cpp


)

target_link_libraries(gui_codecoach
        Qt6::Widgets
        Qt6::Network
)

target_include_directories(gui_codecoach PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
)
