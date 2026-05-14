#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.h"

bool test_dummy(char* text)
{
  if (strcmp("dummy", text) != 0) {
    return false;
  }
  return true;
}

// on teste le jeu par defaut résolu
bool test_game_default_solution()
{
  game g = game_default_solution();
  // on teste si il est gagnant
  if (game_won(g) == true) {
    game_delete(g);
    return true;
  }
  game_delete(g);
  return false;
}

// on teste si la couleure retournée par la fonction est bien celle attendu
// on teste donc toutes les couleures possibles
bool test_game_get_color()
{
  game g = game_default();
  game g1 = game_default_solution();
  bool test1 = false;
  if (game_get_color(g1, 0, 0) == WHITE) {
    test1 = true;
  }
  bool test2 = false;
  if (game_get_color(g1, 4, 0) == BLACK) {
    test2 = true;
  }
  bool test3 = false;
  if (game_get_color(g, 0, 2) == EMPTY) {
    test3 = true;
  }
  game_delete(g);
  game_delete(g1);
  if (test1 && test2 && test3) {
    return true;
  }
  return false;
}

// on teste si le statut des cases est bien celui attendu
// on teste donc plusieurs types de jeux et surtout si les trois statuts différents sont renvoyés
bool test_game_get_status()
{
  constraint cst[DEFAULT_SIZE * DEFAULT_SIZE] = {0,  -1, -1, 3,  -1, -1, 5,  -1, -1, -1, -1, -1, 4,
                                                 -1, 1,  6,  -1, 6,  3,  -1, -1, -1, -1, -1, -1};

  color clr[DEFAULT_SIZE * DEFAULT_SIZE] = {WHITE, WHITE, BLACK, WHITE, WHITE, WHITE, WHITE, BLACK, WHITE,
                                            BLACK, BLACK, BLACK, BLACK, WHITE, WHITE, BLACK, BLACK, WHITE,
                                            WHITE, WHITE, BLACK, BLACK, BLACK, BLACK, WHITE};

  game g = game_default();
  game g1 = game_default_solution();
  game g2w = game_new_ext(DEFAULT_SIZE, DEFAULT_SIZE, cst, clr, true, ORTHO);
  game g3w = game_new_ext(DEFAULT_SIZE, DEFAULT_SIZE, cst, clr, true, ORTHO_EXCLUDE);
  game g4w = game_new_ext(DEFAULT_SIZE, DEFAULT_SIZE, cst, clr, true, FULL_EXCLUDE);
  game_set_color(g, 0, 0, BLACK);
  game_set_color(g, 3, 0, WHITE);
  game_set_color(g2w, 1, 4, WHITE);
  game_set_color(g2w, 3, 0, WHITE);
  game_set_color(g3w, 0, 3, BLACK);
  game_set_color(g3w, 1, 3, BLACK);
  game_set_color(g4w, 3, 4, BLACK);

  bool test1 = (game_get_status(g1, 0, 0) == SATISFIED);
  bool test2 = (game_get_status(g1, 3, 0) == SATISFIED);
  bool test3 = (game_get_status(g1, 2, 4) == SATISFIED);
  bool test4 = (game_get_status(g, 0, 0) == ERROR);
  bool test5 = (game_get_status(g, 3, 0) == ERROR);
  bool test6 = (game_get_status(g, 2, 4) == UNSATISFIED);
  bool test7 = (game_get_status(g2w, 2, 4) == SATISFIED);
  bool test8 = (game_get_status(g2w, 3, 0) == ERROR);
  bool test9 = (game_get_status(g3w, 0, 3) == SATISFIED);
  bool test10 = (game_get_status(g4w, 3, 0) == SATISFIED);
  game_delete(g);
  game_delete(g1);
  game_delete(g2w);
  game_delete(g3w);
  game_delete(g4w);
  if (test1 && test2 && test3 && test4 && test5 && test6 && test7 && test8 && test9 && test10) {
    return true;
  }
  return false;
}

// on teste si un jeu que l'on crée n'a bien aucune contrainte et ne comporte aucune couleure
bool test_game_new_empty()
{
  game g = game_new_empty();
  for (int i = 0; i < DEFAULT_SIZE; i++) {
    for (int j = 0; j < DEFAULT_SIZE; j++) {
      if (game_get_color(g, i, j) != EMPTY || game_get_constraint(g, i, j) != -1) {
        game_delete(g);
        return false;
      }
    }
  }
  game_delete(g);
  return true;
}

// on teste si cette fonction recommence bien la partie en remplaçant toutes les couleures par "EMPTY" et qu'elle ne
// modifie pas les contraintes
bool test_game_restart()
{
  int tab[] = {0, -1, -1, 3, -1, -1, 5, -1, -1, -1, -1, -1, 4, -1, 1, 6, -1, 6, 3, -1, -1, -1, -1, -1, -1};
  ;
  game g = game_default_solution();
  game_restart(g);
  bool test1 = true;
  bool test2 = true;
  int k = 0;
  for (int i = 0; i < game_nb_rows(g); i++) {
    for (int j = 0; j < game_nb_cols(g); j++) {
      if (game_get_color(g, i, j) != EMPTY) {
        test1 = false;
      }
    }
  }
  for (int i = 0; i < game_nb_rows(g); i++) {
    for (int j = 0; j < game_nb_cols(g); j++) {
      if (game_get_constraint(g, i, j) == tab[k]) {
        k++;
      } else {
        test2 = false;
      }
    }
  }

  game gcopy = game_copy(g);
  game_undo(gcopy);
  game_redo(gcopy);
  if (!game_equal(g, gcopy)) {
    game_delete(g);
    game_delete(gcopy);
    return false;
  }
  game_delete(gcopy);
  game_delete(g);
  if (test1 && test2) {
    return true;
  }
  return false;
}

// on teste si la fonction "is_won", renvoie bien "true" quand le jeu est gagnant et "false" quand le jeu est perdant
// on teste bien evidemment cette fonction avec plusieurs types de jeux
bool test_game_won()
{
  constraint cst[] = {0,  -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
                      -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1};
  constraint cst1[] = {1,  -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
                       -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1};
  constraint cst3[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
  color color1[] = {BLACK, BLACK, BLACK, BLACK, BLACK, BLACK, BLACK, BLACK, BLACK, BLACK, BLACK, BLACK, BLACK,
                    BLACK, BLACK, BLACK, BLACK, BLACK, BLACK, BLACK, BLACK, BLACK, BLACK, BLACK, BLACK};
  color color2[] = {WHITE, WHITE, WHITE, WHITE, WHITE, WHITE, WHITE, WHITE, WHITE, WHITE, WHITE, WHITE, WHITE,
                    WHITE, WHITE, WHITE, WHITE, WHITE, WHITE, WHITE, WHITE, WHITE, WHITE, WHITE, WHITE};
  game g = game_default_solution();
  game g1 = game_default();
  game g2 = game_new(cst, color1);
  game g3 = game_new(cst1, color2);
  game g4 = game_new(cst3, color2);
  bool test1 = game_won(g) == true;
  bool test2 = game_won(g1) == false;
  bool test3 = game_won(g2) == false;
  bool test4 = game_won(g3) == false;
  for (int i = 0; i < game_nb_rows(g); i++) {
    for (int j = 0; j < game_nb_cols(g); j++) {
      if (game_get_status(g4, i, j) != SATISFIED) {
        return false;
      }
    }
  }
  if (game_won(g4) != true) {
    game_delete(g);
    game_delete(g1);
    game_delete(g2);
    game_delete(g3);
    game_delete(g4);
    return false;
  }

  game g5 = game_new_ext(DEFAULT_SIZE, DEFAULT_SIZE, cst, color2, true, ORTHO);
  game_set_constraint(g5, 0, 0, 0);
  bool test5 = game_won(g5) == true;
  game_set_color(g5, 0, DEFAULT_SIZE - 1, BLACK);
  bool test6 = game_won(g5) == false;

  game g6 = game_new_ext(DEFAULT_SIZE, DEFAULT_SIZE, cst, color2, true, ORTHO_EXCLUDE);
  game_set_constraint(g6, 0, 0, 0);
  bool test7 = game_won(g6) == true;
  game_set_color(g6, 0, DEFAULT_SIZE - 1, BLACK);
  bool test8 = game_won(g6) == false;

  game g7 = game_new_ext(DEFAULT_SIZE, DEFAULT_SIZE, cst, color2, true, FULL_EXCLUDE);
  game_set_constraint(g7, 0, 0, 0);
  bool test9 = game_won(g7) == true;
  game_set_color(g7, 0, DEFAULT_SIZE - 1, BLACK);
  bool test10 = game_won(g7) == false;

  game_delete(g);
  game_delete(g1);
  game_delete(g2);
  game_delete(g3);
  game_delete(g4);
  game_delete(g5);
  game_delete(g6);
  game_delete(g7);
  if (!test1 || !test2 || !test3 || !test4 || !test5 || !test6 || !test7 || !test8 || !test9 || !test10) {
    return false;
  }
  return true;
}

// on teste si la fonction nous renvoie bien le nombre de colonne d'un jeu
bool test_game_nb_cols(void)
{
  game g = game_new_empty_ext(8, 2, false, FULL);
  game g2 = game_new_empty_ext(2, 8, false, FULL);
  if (game_nb_cols(g) != 2 || game_nb_cols(g2) != 8) {
    game_delete(g2);
    game_delete(g);
    return false;
  }
  game_delete(g2);
  game_delete(g);
  return true;
}

// on teste si la fonction crée bien le jeu que l'on souhaite avec tous les paramètres demander (contraintes, couleurs,
// nombre de colonnes/lignes, type de jeu)
bool test_game_new_ext(void)
{
  constraint cst[6 * 5] = {0, -1, -1, 3, -1, -1, 5,  -1, -1, -1, -1, -1, 4,  -1, 1,
                           6, -1, 6,  3, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1};
  color color[6 * 5] = {BLACK, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY,
                        EMPTY, EMPTY, EMPTY, EMPTY, WHITE, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY,
                        EMPTY, EMPTY, BLACK, EMPTY, EMPTY, EMPTY, EMPTY, BLACK, EMPTY, EMPTY};
  game g = game_new_ext(5, 5, cst, color, true, ORTHO);
  for (int i = 0; i < game_nb_rows(g); i++) {
    for (int j = 0; j < game_nb_cols(g); j++) {
      if (game_get_constraint(g, i, j) != cst[i * game_nb_cols(g) + j] ||
          game_get_color(g, i, j) != color[i * game_nb_cols(g) + j]) {
        game_delete(g);
        return false;
      }
    }
  }
  game g2 = game_new_ext(7, 5, cst, color, false, FULL_EXCLUDE);
  if (game_is_wrapping(g) != true || game_get_neighbourhood(g) != ORTHO || game_nb_cols(g) != 5 ||
      game_nb_rows(g) != 5) {
    game_delete(g);
    game_delete(g2);
    return false;
  }
  if (game_is_wrapping(g2) != false || game_get_neighbourhood(g2) != FULL_EXCLUDE || game_nb_cols(g2) != 5 ||
      game_nb_rows(g2) != 7) {
    game_delete(g);
    game_delete(g2);
    return false;
  }
  game_delete(g);
  game_delete(g2);
  return true;
}

// on teste si cette fonction défait correctement un jeu quand on lui demande de rejouer le coup d'avant
bool test_game_undo(void)
{
  game g = game_default();
  game gcopy = game_copy(g);
  game_play_move(g, 0, 0, WHITE);
  game gcopy2 = game_copy(g);
  game_undo(g);
  if (game_equal(g, gcopy) == false || game_equal(g, gcopy2)) {
    game_delete(gcopy2);
    game_delete(g);
    game_delete(gcopy);
    return false;
  }
  game_delete(gcopy2);
  game_delete(gcopy);
  game_play_move(g, 0, 1, BLACK);
  game gcopy3 = game_copy(g);
  game_play_move(g, 0, 0, WHITE);
  game gcopy4 = game_copy(g);
  game_undo(g);
  if (game_equal(g, gcopy3) == false || game_equal(g, gcopy4)) {
    game_delete(gcopy4);
    game_delete(g);
    game_delete(gcopy3);
    return false;
  }
  game g5 = game_new_empty_ext(5, 6, true, FULL);
  game g6 = game_new_empty_ext(5, 6, true, FULL);
  game_undo(g5);
  if (!game_equal(g5, g6)) {
    game_delete(g5);
    game_delete(g6);
    return false;
  }
  game g7 = game_default();
  game_play_move(g7, 0, 0, WHITE);
  game_play_move(g7, 0, 1, WHITE);
  game_undo(g7);
  if (game_get_color(g7, 0, 1) != EMPTY) {
    game_delete(g7);
    return false;
  }
  game_redo(g7);
  if (game_get_color(g7, 0, 1) != WHITE) {
    game_delete(g7);
    return false;
  }
  game_undo(g7);
  game_undo(g7);
  if (game_get_color(g7, 0, 1) != EMPTY || game_get_color(g7, 0, 0) != EMPTY) {
    game_delete(g7);
    return false;
  }
  game_redo(g7);
  if (game_get_color(g7, 0, 0) != WHITE) {
    game_delete(g7);
    return false;
  }
  game_play_move(g7, 1, 1, BLACK);
  game_undo(g7);
  game_redo(g7);
  if (game_get_color(g7, 1, 1) != BLACK) {
    game_delete(g7);
    return false;
  }
  game_play_move(g7, 3, 3, WHITE);
  game_play_move(g7, 3, 3, BLACK);
  game_undo(g7);
  if (game_get_color(g7, 3, 3) != WHITE) {
    game_delete(g7);
    return false;
  }
  // game g10 = game_default();
  // game gcopy10 = game_copy(g);
  // for(int i = 0 ; i < )
  game_delete(g7);
  game_delete(g5);
  game_delete(g6);
  game_delete(gcopy4);
  game_delete(g);
  game_delete(gcopy3);
  return true;
}

void usage(int argc, char* argv[])
{
  fprintf(stderr, "Usage: %s <testname> [<...>]\n", argv[0]);
  exit(EXIT_FAILURE);
}

int main(int argc, char* argv[])
{
  if (argc == 1) usage(argc, argv);

  // start test
  fprintf(stderr, "=> Start test \"%s\"\n", argv[1]);
  bool ok = false;
  if (strcmp("dummy", argv[1]) == 0)
    ok = test_dummy(argv[1]);
  else if (strcmp("game_default_solution", argv[1]) == 0)
    ok = test_game_default_solution();
  else if (strcmp("game_get_color", argv[1]) == 0)
    ok = test_game_get_color();
  else if (strcmp("game_get_status", argv[1]) == 0)
    ok = test_game_get_status();
  else if (strcmp("game_new_empty", argv[1]) == 0)
    ok = test_game_new_empty();
  else if (strcmp("game_restart", argv[1]) == 0)
    ok = test_game_restart();
  else if (strcmp("game_won", argv[1]) == 0)
    ok = test_game_won();
  else if (strcmp("game_nb_cols", argv[1]) == 0)
    ok = test_game_nb_cols();
  else if (strcmp("game_new_ext", argv[1]) == 0)
    ok = test_game_new_ext();
  else if (strcmp("game_undo", argv[1]) == 0)
    ok = test_game_undo();
  else {
    fprintf(stderr, "Error: test \"%s\" not found!\n", argv[1]);
    exit(EXIT_FAILURE);
  }

  // print test result
  if (ok) {
    fprintf(stderr, "Test \"%s\" finished: SUCCESS\n", argv[1]);
    return EXIT_SUCCESS;
  } else {
    fprintf(stderr, "Test \"%s\" finished: FAILURE\n", argv[1]);
    return EXIT_FAILURE;
  }
}
