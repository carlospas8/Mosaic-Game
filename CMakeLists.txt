cmake_minimum_required(VERSION 3.2)

project(GAME_TEXT C)

include(CTest)

include(sdl2.cmake)
message(STATUS "SDL2 include dir: ${SDL2_ALL_INC}")
message(STATUS "SDL2 all libraries: ${SDL2_ALL_LIBS}")

enable_testing()
 

set(CMAKE_VERBOSE_MAKEFILE ON)

set(CMAKE_C_FLAGS "-std=c99 -g  -Wall")
set(CMAKE_C_FLAGS_DEBUG "-g  --coverage")
set(CMAKE_C_FLAGS_RELEASE "-DNDBUG -O3")

link_directories(${CMAKE_SOURCE_DIR})

add_library(game game.c game_aux.c game_ext.c queue.c game_tools.c game_private.c)

add_executable(game_text game_text.c )
add_executable(game_solve game_solve.c )
add_executable(game_test_cpascualmira game_test_cpascualmira.c)
add_executable(game_test_lchataignoux game_test_lchataignoux.c)
add_executable(game_test_mcara game_test_mcara.c)



target_link_libraries(game_text game) 
target_link_libraries(game_solve game) 
target_link_libraries(game_test_cpascualmira game)
target_link_libraries(game_test_lchataignoux game)
target_link_libraries(game_test_mcara game)

## compilation rules
include_directories(${SDL2_ALL_INC})
add_executable(minimal minimal.c)
target_link_libraries(minimal ${SDL2_ALL_LIBS} m)
add_executable(model main.c model.c)
target_link_libraries(model ${SDL2_ALL_LIBS} game)

## copy useful ressources in the build directory
file(COPY res DESTINATION ${CMAKE_CURRENT_BINARY_DIR})
 

add_test(test_cpascualmira_dummy ./game_test_cpascualmira dummy)
add_test(test_cpascualmira_copy ./game_test_cpascualmira game_copy)
add_test(test_cpascualmira_delete ./game_test_cpascualmira game_delete)
add_test(test_cpascualmira_get_constraint ./game_test_cpascualmira game_get_constraint)
add_test(test_cpascualmira_nb_neighbors ./game_test_cpascualmira game_nb_neighbors)
add_test(test_cpascualmira_test_play_move ./game_test_cpascualmira game_play_move)
add_test(test_cpascualmira_set_color ./game_test_cpascualmira game_set_color)
add_test(test_lchataignoux_dummy ./game_test_lchataignoux dummy)
add_test(test_lchataignoux_default_solution ./game_test_lchataignoux game_default_solution)
add_test(test_lchataignoux_get_color ./game_test_lchataignoux game_get_color)
add_test(test_lchataignoux_get_status ./game_test_lchataignoux game_get_status)
add_test(test_lchataignoux_new_empty ./game_test_lchataignoux game_new_empty)
add_test(test_lchataignoux_test_restart ./game_test_lchataignoux game_restart)
add_test(test_lchataignoux_won ./game_test_lchataignoux game_won)
add_test(test_mcara_dummy ./game_test_mcara dummy)
add_test(test_mcara_default ./game_test_mcara game_default)
add_test(test_mcara_equal ./game_test_mcara game_equal)
add_test(test_mcara_next_square ./game_test_mcara game_get_next_square)
add_test(test_mcara_next_square2 ./game_test_mcara game_get_next_square_v2)
add_test(test_mcara_new ./game_test_mcara game_new)
add_test(test_mcara_print ./game_test_mcara game_print)
add_test(test_mcara_set_constraint ./game_test_mcara game_set_constraint)

add_test(test_cpascualmira_nb_rows ./game_test_cpascualmira game_nb_rows)
add_test(test_cpascualmira_get_neighbourhood ./game_test_cpascualmira game_get_neighbourhood)
add_test(test_lchataignoux_nb_cols ./game_test_lchataignoux game_nb_cols)
add_test(test_lchataignoux_new_ext ./game_test_lchataignoux game_new_ext)
add_test(test_mcara_is_wrapping ./game_test_mcara game_is_wrapping)
add_test(test_mcara_new_empty_ext ./game_test_mcara game_new_empty_ext)
add_test(test_lchataignoux_undo ./game_test_lchataignoux game_undo)
add_test(test_mcara_redo ./game_test_mcara game_redo)

add_test(test_mcara_load ./game_test_mcara game_load)
add_test(test_mcara_save ./game_test_mcara game_save)


file(COPY ${CMAKE_CURRENT_SOURCE_DIR}/default.txt DESTINATION ${CMAKE_CURRENT_BINARY_DIR})
file(COPY ${CMAKE_CURRENT_SOURCE_DIR}/game_2x2.txt DESTINATION ${CMAKE_CURRENT_BINARY_DIR})







