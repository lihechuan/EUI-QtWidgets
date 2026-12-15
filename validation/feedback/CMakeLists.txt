cmake_minimum_required(VERSION 3.20)
project(EUIFeedbackCheck LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)

include(../WidgetChecks.cmake)

add_quick_check(feedback_parity main.cpp)
add_quick_check(dialog_parity dialog.cpp)
add_quick_check(dynamic_dialog_parity dynamic-dialog.cpp)
add_quick_check(popover_parity popover.cpp)

add_quick_check(toast_parity toast.cpp)
add_widget_check(toast_queue toast-queue.cpp)
add_quick_check(messagebox_parity messagebox.cpp)

add_quick_check(loading_parity loading.cpp)
add_quick_check(alert_parity alert.cpp)
