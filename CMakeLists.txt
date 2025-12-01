cmake_minimum_required(VERSION 3.20)
project(codecoach_backend LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Driver de MongoDB C++
find_package(mongocxx REQUIRED)
find_package(bsoncxx REQUIRED)

# ==========================
#  problem_manager
# ==========================
add_executable(problem_manager
        problem_manager/main.cpp
        problem_manager/Problem.h
        problem_manager/ProblemRepository.h
        problem_manager/ProblemRepository.cpp
)

target_include_directories(problem_manager PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/extern
        ${CMAKE_CURRENT_SOURCE_DIR}/problem_manager
)

target_link_libraries(problem_manager PRIVATE
        mongo::mongocxx_shared
        mongo::bsoncxx_shared
)

# ==========================
#  eval_engine
# ==========================
add_executable(eval_engine
        eval_engine/main.cpp
        eval_engine/Runner.h
        eval_engine/Runner.cpp
        problem_manager/Problem.h
        problem_manager/ProblemRepository.h
        problem_manager/ProblemRepository.cpp
)

target_include_directories(eval_engine PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/extern
        ${CMAKE_CURRENT_SOURCE_DIR}/problem_manager
        ${CMAKE_CURRENT_SOURCE_DIR}/eval_engine
)

target_link_libraries(eval_engine PRIVATE
        mongo::mongocxx_shared
        mongo::bsoncxx_shared
)



add_executable(solution_analyzer
        solution_analyzer/main.cpp
        solution_analyzer/Analyzer.h
        solution_analyzer/Analyzer.cpp
        problem_manager/Problem.h
        problem_manager/ProblemRepository.h
        problem_manager/ProblemRepository.cpp
        eval_engine/Runner.h
)

target_include_directories(solution_analyzer PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/extern
        ${CMAKE_CURRENT_SOURCE_DIR}/problem_manager
        ${CMAKE_CURRENT_SOURCE_DIR}/eval_engine
        ${CMAKE_CURRENT_SOURCE_DIR}/solution_analyzer
)


target_link_libraries(solution_analyzer PRIVATE
        mongo::mongocxx_shared
        mongo::bsoncxx_shared

)

add_subdirectory(gui_codecoach)
