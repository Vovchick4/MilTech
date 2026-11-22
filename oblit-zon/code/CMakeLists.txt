# Опис проєкту для CMake. Тобі НЕ треба його змінювати.
cmake_minimum_required(VERSION 3.16)
project(oblit_zon CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Планувальник: карта, BFS, маршрут. Не потребує ні MAVSDK, ні симулятора.
add_library(planner grid.cpp pathfinding.cpp route.cpp)

add_executable(plan plan.cpp)
target_link_libraries(plan planner)

add_executable(tests tests.cpp)
target_link_libraries(tests planner)

# Польоти — тільки якщо встановлено MAVSDK (урок 4 і далі).
find_package(MAVSDK QUIET)
if(MAVSDK_FOUND)
    add_library(flight flight.cpp)
    target_link_libraries(flight planner MAVSDK::mavsdk)
    foreach(program fly final_task)
        add_executable(${program} ${program}.cpp)
        target_link_libraries(${program} flight)
    endforeach()
    if(EXISTS ${CMAKE_SOURCE_DIR}/rishennya/final_task_solution.cpp)
        add_executable(final_task_solution rishennya/final_task_solution.cpp)
        target_link_libraries(final_task_solution flight)
    endif()
else()
    message(STATUS "MAVSDK не знайдено: збираю тільки plan і tests (уроки 1–3)")
endif()
