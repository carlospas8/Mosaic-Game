#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.h"

// tests de Carlos Pascual Miralles

#define ASSERT(expr)                                                                  \
  do {                                                                                \
    if ((expr) == 0) {                                                                \
      fprintf(stderr, "[%s:%d] Assertion '%s' failed!\n", __FILE__, __LINE__, #expr); \
      abort();                                                                        \
    }                                                                                 \
  } while (0)

bool test_dummy(char* s)
{
  if (strcmp("dummy", s) != 0) {
    return false;
  } else {
    return true;
  }
}

bool test_game_copy(void)
{
  game g = game_new_empty_ext(5, 5, true, FULL);
  game g2 = game_copy(g);
  if (game_equal(g, g2) == true) {
    game_delete(g);
    game_delete(g2);
    return true;
  }
  game_delete(g);
  game_delete(g2);
  return false;
}

bool test_game_delete(void)
{
  game g = game_default_solution();
  game g2 = game_copy(g);
  game_delete(g);
  game_delete(g2);
  return true;
}

// vérification de la validité de la constraint pour chaque case

bool test_game_get_constraint(void)
{
  game g = game_default();
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      constraint n = game_get_constraint(g, i, j);
      if (n < -1 || n > 9) {
        game_delete(g);
        return false;
      }
    }
  }
  game_delete(g);
  return true;
}

// on crée un jeu dont on connait les données avec cst et clr et on compare la valeur
// attendue (calculée manuellement) avec celle renvoyée par la fonction testée

bool test_game_nb_neighbors(void)
{
  constraint cst[DEFAULT_SIZE * DEFAULT_SIZE] = {0,  -1, -1, 3,  -1, -1, 5,  -1, -1, -1, -1, -1, 4,
                                                 -1, 1,  6,  -1, 6,  3,  -1, -1, -1, -1, -1, -1};

  color clr[DEFAULT_SIZE * DEFAULT_SIZE] = {WHITE, WHITE, BLACK, WHITE, WHITE, WHITE, WHITE, BLACK, WHITE,
                                            BLACK, BLACK, BLACK, BLACK, WHITE, WHITE, BLACK, BLACK, WHITE,
                                            WHITE, WHITE, BLACK, BLACK, BLACK, BLACK, WHITE};
  game g = game_default_solution();
  game g2 = game_default();
  game g2w = game_new_ext(5, 5, cst, clr, false, ORTHO);
  game g3w = game_new_ext(5, 5, cst, clr, true, ORTHO);
  int n1 = game_nb_neighbors(g, 0, 0, BLACK);
  int n5 = game_nb_neighbors(g, 4, 4, BLACK);
  int n2 = game_nb_neighbors(g, 0, 0, WHITE);
  int n3 = game_nb_neighbors(g, 0, 0, EMPTY);
  int n4 = game_nb_neighbors(g2, 0, 0, EMPTY);
  int n6 = game_nb_neighbors(g2, 0, 0, WHITE);
  int n7 = game_nb_neighbors(g2w, 0, 0, WHITE);
  int n8 = game_nb_neighbors(g3w, 0, 0, WHITE);
  if (n1 != 0 || n2 != 4 || n3 != 0 || n4 != 4 || n6 != 0 || n5 != 1 || n7 != 3 || n8 != 4) {
    game_delete(g);
    game_delete(g2);
    game_delete(g2w);
    game_delete(g3w);
    return false;
  }
  game_delete(g);
  game_delete(g2);
  game_delete(g2w);
  game_delete(g3w);
  return true;
}

// on crée deux jeus dont on connait les données et on compare la valeur
// attendue avec celle renvoyée par la fonction testée

bool test_game_play_move(void)
{
  game g = game_default();
  game g2 = game_default_solution();
  game_play_move(g, 0, 0, WHITE);
  game_play_move(g, 0, 3, BLACK);
  game_play_move(g, 4, 4, EMPTY);
  game_play_move(g2, 4, 4, EMPTY);
  color n1 = game_get_color(g, 0, 0);
  color n2 = game_get_color(g, 0, 3);
  color n3 = game_get_color(g, 4, 4);
  color n4 = game_get_color(g2, 4, 4);
  if (n1 != WHITE || n2 != BLACK || n3 != EMPTY || n4 != EMPTY) {
    game_delete(g);
    game_delete(g2);
    return false;
  }
  game_delete(g);
  game_delete(g2);
  return true;
}

// on crée deux jeus dont on connait les données et on compare la valeur
// attendue avec celle renvoyée par la fonction testée

bool test_game_set_color(void)
{
  game g = game_default();
  game_set_color(g, 0, 0, WHITE);
  game_set_color(g, 0, 3, BLACK);
  game_set_color(g, 4, 4, EMPTY);
  color n1 = game_get_color(g, 0, 0);
  color n2 = game_get_color(g, 0, 3);
  color n3 = game_get_color(g, 4, 4);
  if (n1 != WHITE || n2 != BLACK || n3 != EMPTY) {
    game_delete(g);
    return false;
  }
  game_delete(g);
  return true;
}

bool test_game_get_neighbourhood(void)
{
  game g = game_new_empty_ext(5, 6, false, ORTHO);
  if (game_get_neighbourhood(g) != ORTHO) {
    game_delete(g);
    return false;
  }
  game g2 = game_new_empty_ext(5, 6, false, FULL_EXCLUDE);
  if (game_get_neighbourhood(g2) != FULL_EXCLUDE) {
    game_delete(g);
    game_delete(g2);
    return false;
  }

  game_delete(g);
  game_delete(g2);
  return true;
}

bool test_game_nb_rows(void)
{
  game g = game_new_empty_ext(2, 8, false, FULL);
  game g2 = game_new_empty_ext(8, 2, false, FULL);
  if (game_nb_rows(g) != 2 || game_nb_rows(g2) != 8) {
    game_delete(g2);
    game_delete(g);
    return false;
  }
  game_delete(g2);
  game_delete(g);
  return true;
}

void usage(int argc, char* argv[])
{
  fprintf(stderr, "Usage: %s <testname> [<...>]\n", argv[0]);
  exit(EXIT_FAILURE);
}

// utilisation du modèle donné en cours
int main(int argc, char* argv[])
{
  if (argc == 1) {
    usage(argc, argv);
  }
  // start test
  fprintf(stderr, "=> Start test \"%s\"\n", argv[1]);
  bool ok = false;
  if (strcmp("dummy", argv[1]) == 0)
    ok = test_dummy(argv[1]);
  else if (strcmp("game_copy", argv[1]) == 0)
    ok = test_game_copy();
  else if (strcmp("game_delete", argv[1]) == 0)
    ok = test_game_delete();
  else if (strcmp("game_get_constraint", argv[1]) == 0)
    ok = test_game_get_constraint();
  else if (strcmp("game_nb_neighbors", argv[1]) == 0)
    ok = test_game_nb_neighbors();
  else if (strcmp("game_play_move", argv[1]) == 0)
    ok = test_game_play_move();
  else if (strcmp("game_set_color", argv[1]) == 0)
    ok = test_game_set_color();
  else if (strcmp("game_nb_rows", argv[1]) == 0)
    ok = test_game_nb_rows();
  else if (strcmp("game_get_neighbourhood", argv[1]) == 0)
    ok = test_game_get_neighbourhood();
  else {
    fprintf(stderr, "Error: test \"%s\" not found!\n", argv[1]);
    exit(EXIT_FAILURE);
  }

  if (ok) {
    fprintf(stderr, "Test \"%s\" finished: SUCCESS\n", argv[1]);
    return EXIT_SUCCESS;
  } else {
    fprintf(stderr, "Test \"%s\" finished: FAILURE\n", argv[1]);
    return EXIT_FAILURE;
  }
}
