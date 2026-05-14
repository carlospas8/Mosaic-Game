#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_tools.h"

bool test_dummy(char* name)
{
  if (strcmp("dummy", name) != 0) {
    return false;
  }
  return true;
}
/**
 * @brief Test unitaire pour la fonction game_default().
 *
 * Cette fonction teste la justesse de la fonction game_default(),
 * en s'assurant qu'elle crée une instance de jeu avec les paramètres par défaut attendus.
 *
 * @return true si le test réussit, false sinon.
 */
bool test_game_default()
{
  // Créer une instance de jeu grâce à la focntion game_default()
  game g = game_default();
  // Initialisation d'un indicateur pour suivre le résultat du jeu
  bool testReussi = true;
  // Définition des contraintes attendues pour un jeu de taille 5x5
  int tab[5][5] = {
      {0, -1, -1, 3, -1}, {-1, 5, -1, -1, -1}, {-1, -1, 4, -1, 1}, {6, -1, 6, 3, -1}, {-1, -1, -1, -1, -1}};
  // Vérification de la taille du jeu
  if (DEFAULT_SIZE != 5) {
    game_delete(g);
    testReussi = false;
  }
  // Vérification des contraintes et des couleurs du jeu et qu'elles correspondent bien à celle attendues
  for (int i = 0; i < game_nb_rows(g); i++) {
    for (int j = 0; j < game_nb_cols(g); j++) {
      int n = game_get_constraint(g, i, j);
      if (n < -1 || n > 9 || n != tab[i][j] || game_get_color(g, i, j) != EMPTY) {
        game_delete(g);
        testReussi = false;
      }
    }
  }
  /*Supression de l'instance à la fin du test*/
  game_delete(g);
  return testReussi;
}

/**
 * @brief Test unitaire pour la fonction game_equal().
 *
 * Cette fonction teste la justesse de la fonction game_equal(),
 * en vérifiant si elle identifie correctement l'égalité ou la différence entre deux instances de jeu.
 *
 * @return true si le test réussit, false sinon.
 */
bool test_game_equal()
{
  /*test avec des tableaux égaux*/
  game g1 = game_default();
  game g2 = game_default();
  if (game_equal(g1, g2) == false) {
    game_delete(g1);
    game_delete(g2);
    return false;
  }
  /*test avec des tableaux différents (couleur)*/
  game_set_color(g2, 0, 0, BLACK);
  if (game_equal(g1, g2) == true) {
    game_delete(g1);
    game_delete(g2);
    return false;
  }
  /*test avec des tableaux différents (couleur)*/
  game_set_constraint(g2, 0, 0, 6);
  if (game_equal(g1, g2) == true) {
    game_delete(g1);
    game_delete(g2);
    return false;
  }
  /*test avec des jeux différents de taille et de configuration*/
  game g3 = game_new_empty_ext(5, 6, true, FULL_EXCLUDE);
  game g4 = game_new_empty_ext(5, 6, false, FULL_EXCLUDE);
  game g5 = game_new_empty_ext(5, 6, true, ORTHO);
  game g6 = game_new_empty_ext(5, 6, true, ORTHO_EXCLUDE);

  if (game_equal(g3, g4) || game_equal(g3, g5) || game_equal(g3, g6) || game_equal(g5, g4) || game_equal(g6, g4) ||
      game_equal(g5, g6)) {
    game_delete(g3);
    game_delete(g4);
    game_delete(g5);
    game_delete(g6);
    return false;
  }
  /*Supression des jeux si tout c'est bien dérouler*/
  game_delete(g1);
  game_delete(g2);
  game_delete(g3);
  game_delete(g4);
  game_delete(g5);
  game_delete(g6);
  return true;
}

/**
 * @brief Test unitaire pour la fonction game_get_next_square().
 *
 * Cette fonction teste la justesse de la fonction game_get_next_square(),
 * en vérifiant si elle renvoie correctement les coordonnées du carré voisin dans différentes directions.
 *
 * @return true si le test réussit, false sinon.
 */
bool test_game_get_next_square()
{
  /*Création d'une instance de jue grâce à game_default()*/
  game g = game_default();
  uint pi;
  uint pj;
  uint pi1;
  uint pj1;
  /*test avec une coordonnée pour UP */
  if (game_get_next_square(g, 0, 0, UP, &pi, &pj) == true || game_get_next_square(g, 3, 1, UP, &pi1, &pj1) == false) {
    if (pi < 0 || pi > DEFAULT_SIZE || pj < 0 || pj > DEFAULT_SIZE || pi1 < 0 || pi1 > DEFAULT_SIZE || pj1 < 0 ||
        pj1 > DEFAULT_SIZE)
      game_delete(g);
    return false;
  }
  /*test avec une coordonnée pour DOWN*/
  if (game_get_next_square(g, 4, 4, DOWN, &pi, &pj) == true ||
      game_get_next_square(g, 3, 1, DOWN, &pi1, &pj1) == false) {
    if (pi < 0 || pi > DEFAULT_SIZE || pj < 0 || pj > DEFAULT_SIZE || pi1 < 0 || pi1 > DEFAULT_SIZE || pj1 < 0 ||
        pj1 > DEFAULT_SIZE)
      game_delete(g);
    return false;
  }
  /*test avec une coordonnée pour LEFT*/
  if (game_get_next_square(g, 0, 0, LEFT, &pi, &pj) == true ||
      game_get_next_square(g, 3, 1, LEFT, &pi1, &pj1) == false) {
    if (pi < 0 || pi > DEFAULT_SIZE || pj < 0 || pj > DEFAULT_SIZE || pi1 < 0 || pi1 > DEFAULT_SIZE || pj1 < 0 ||
        pj1 > DEFAULT_SIZE)
      game_delete(g);
    return false;
  }
  /*test avec une coordonnée pour RIGHT*/
  if (game_get_next_square(g, 4, 4, RIGHT, &pi, &pj) == true ||
      game_get_next_square(g, 3, 1, RIGHT, &pi1, &pj1) == false) {
    if (pi < 0 || pi > DEFAULT_SIZE || pj < 0 || pj > DEFAULT_SIZE || pi1 < 0 || pi1 > DEFAULT_SIZE || pj1 < 0 ||
        pj1 > DEFAULT_SIZE)
      game_delete(g);
    return false;
  }
  /*test avec une coordonnée pour UP_LEFT*/
  if (game_get_next_square(g, 0, 0, UP_LEFT, &pi, &pj) == true ||
      game_get_next_square(g, 3, 1, UP_LEFT, &pi1, &pj1) == false) {
    if (pi < 0 || pi > DEFAULT_SIZE || pj < 0 || pj > DEFAULT_SIZE || pi1 < 0 || pi1 > DEFAULT_SIZE || pj1 < 0 ||
        pj1 > DEFAULT_SIZE)
      game_delete(g);
    return false;
  }
  /*test avec une coordonnée pour UP_RIGHT */
  if (game_get_next_square(g, 4, 4, UP_RIGHT, &pi, &pj) == true ||
      game_get_next_square(g, 3, 1, UP_RIGHT, &pi1, &pj1) == false) {
    if (pi < 0 || pi > DEFAULT_SIZE || pj < 0 || pj > DEFAULT_SIZE || pi1 < 0 || pi1 > DEFAULT_SIZE || pj1 < 0 ||
        pj1 > DEFAULT_SIZE)
      game_delete(g);
    return false;
  }
  /*test avec une coordonnée pour DOWN_LEFT*/
  if (game_get_next_square(g, 4, 4, DOWN_LEFT, &pi, &pj) == true ||
      game_get_next_square(g, 3, 1, DOWN_LEFT, &pi1, &pj1) == false) {
    if (pi < 0 || pi > DEFAULT_SIZE || pj < 0 || pj > DEFAULT_SIZE || pi1 < 0 || pi1 > DEFAULT_SIZE || pj1 < 0 ||
        pj1 > DEFAULT_SIZE)
      game_delete(g);
    return false;
  }
  /*test avec une coordonnée pour DOWN_RIGHT*/
  if (game_get_next_square(g, 4, 4, DOWN_RIGHT, &pi, &pj) == true ||
      game_get_next_square(g, 3, 1, DOWN_RIGHT, &pi1, &pj1) == false) {
    if (pi < 0 || pi > DEFAULT_SIZE || pj < 0 || pj > DEFAULT_SIZE || pi1 < 0 || pi1 > DEFAULT_SIZE || pj1 < 0 ||
        pj1 > DEFAULT_SIZE)
      game_delete(g);
    return false;
  }
  /*Test avec une coordonnées pour laquelle il n'y a pas de voisin*/
  uint n;
  uint m;
  if (game_get_next_square(g, 3, 0, LEFT, &n, &m) != false) {
    game_delete(g);
    return false;
  }
  game_delete(g);
  return true;
}

/**
 * @brief Test unitaire pour la fonction game_get_next_square() (version 2).
 *
 * Cette fonction teste la justesse de la fonction game_get_next_square(),
 * en vérifiant si elle renvoie correctement les coordonnées du carré voisin dans différentes directions
 * pour une grille de jeu étendue.
 *
 * @return true si le test réussit, false sinon.
 */
bool v2_test_game_get_next_square()
{
  /*Création d'une instance de jeu grâce à la fonction game_new_empty_ext()*/
  game g = game_new_empty_ext(5, 6, true, FULL);
  uint pi;
  uint pj;
  uint pi1;
  uint pj1;
  /*test avec une coordonnée pour UP */
  if (game_get_next_square(g, 0, 0, UP, &pi, &pj) == false || game_get_next_square(g, 3, 1, UP, &pi1, &pj1) == false) {
    game_delete(g);
    return false;
  }
  /*test avec une coordonnée pour DOWN*/
  if (game_get_next_square(g, 4, 4, DOWN, &pi, &pj) == false ||
      game_get_next_square(g, 3, 1, DOWN, &pi1, &pj1) == false) {
    game_delete(g);
    return false;
  }
  /*test avec une coordonnée pour LEFT*/
  if (game_get_next_square(g, 0, 0, LEFT, &pi, &pj) == false ||
      game_get_next_square(g, 3, 1, LEFT, &pi1, &pj1) == false) {
    game_delete(g);
    return false;
  }
  /*test avec une coordonnée pour RIGHT*/
  if (game_get_next_square(g, 4, 4, RIGHT, &pi, &pj) == false ||
      game_get_next_square(g, 3, 1, RIGHT, &pi1, &pj1) == false) {
    game_delete(g);
    return false;
  }
  /*test avec une coordonnée pour UP_LEFT*/
  if (game_get_next_square(g, 0, 0, UP_LEFT, &pi, &pj) == false ||
      game_get_next_square(g, 3, 1, UP_LEFT, &pi1, &pj1) == false) {
    game_delete(g);
    return false;
  }
  /*test avec une coordonnée pour UP_RIGHT */
  if (game_get_next_square(g, 4, 4, UP_RIGHT, &pi, &pj) == false ||
      game_get_next_square(g, 3, 1, UP_RIGHT, &pi1, &pj1) == false) {
    game_delete(g);
    return false;
  }
  /*test avec une coordonnée pour DOWN_LEFT*/
  if (game_get_next_square(g, 4, 4, DOWN_LEFT, &pi, &pj) == false ||
      game_get_next_square(g, 3, 1, DOWN_LEFT, &pi1, &pj1) == false) {
    game_delete(g);
    return false;
  }
  /*test avec une coordonnée pour DOWN_RIGHT*/
  if (game_get_next_square(g, 4, 4, DOWN_RIGHT, &pi, &pj) == false ||
      game_get_next_square(g, 3, 1, DOWN_RIGHT, &pi1, &pj1) == false) {
    game_delete(g);
    return false;
  }
  /*Test avec une coordonnée pour laquelle il n'y a pas de voisin*/
  uint n;
  uint m;
  if (game_get_next_square(g, 3, 0, LEFT, &n, &m) == false) {
    game_delete(g);
    return false;
  }
  game_delete(g);
  return true;
}

/**
 * @brief Test unitaire pour la fonction game_new().
 *
 * Cette fonction teste la création d'une nouvelle instance de jeu avec des contraintes et des couleurs spécifiées.
 *
 * @return true si le test réussit, false sinon.
 */
bool test_game_new()
{
  /*Définition des contraintes attendues pour chaque case*/
  constraint cst[DEFAULT_SIZE * DEFAULT_SIZE] = {0,  -1, -1, 3,  -1, -1, 5,  -1, -1, -1, -1, -1, 4,
                                                 -1, 1,  6,  -1, 6,  3,  -1, -1, -1, -1, -1, -1};
  /*Définition des couleurs attendues pour chaque case*/
  color color[DEFAULT_SIZE * DEFAULT_SIZE] = {BLACK, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY,
                                              EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, WHITE, EMPTY, EMPTY, EMPTY,
                                              EMPTY, EMPTY, EMPTY, EMPTY, BLACK, EMPTY, EMPTY};
  /*Création de l'instance de jeu grâce à la fonction game_new()*/
  game g = game_new(cst, color);
  /*Vérifie que les contraintes et les couleurs du jeu crée correspondent à celle contenues dans les tableaux cst et
   * color*/
  for (int i = 0; i < DEFAULT_SIZE; i++) {
    for (int j = 0; j < DEFAULT_SIZE; j++) {
      if (game_get_constraint(g, i, j) != cst[i * DEFAULT_SIZE + j] ||
          game_get_color(g, i, j) != color[i * DEFAULT_SIZE + j]) {
        /*Si les contraintes ou la couleur n'est pas vérifier, supprimer l'instance de jeu g et retourner false*/
        game_delete(g);
        return false;
      }
    }
  }
  game_delete(g);
  return true;
}

/**
 * @brief Test unitaire pour la fonction game_print().
 *
 * Cette fonction teste l'affichage de la grille de jeu en utilisant la fonction game_print().
 *
 * @return true après l'affichage, puisque la fonction ne génère pas d'erreurs.
 */
bool test_game_print(void)
{
  /*Création de l'instance de jeu grâce à la fonction game_default()*/
  game g = game_default();
  /*Afficher la grille du jeu*/
  game_print(g);
  /*Suppression de l'instance de jeu g*/
  game_delete(g);
  /*Renvoyer true après l'affichage*/
  return true;
}

/**
 * @brief Test unitaire pour la fonction game_set_constraint().
 *
 * Cette fonction teste la modification d'une contrainte dans une instance de jeu.
 *
 * @return true si le test réussit, false sinon.
 */
bool test_game_set_constraint()
{
  /*Définition des contraintes initilaes attendues*/
  constraint cst[DEFAULT_SIZE][DEFAULT_SIZE] = {
      {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, 1}, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}};
  /*Définition des couleurs initiales attendues*/
  color color[DEFAULT_SIZE][DEFAULT_SIZE] = {{BLACK, EMPTY, EMPTY, EMPTY, EMPTY},
                                             {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
                                             {EMPTY, EMPTY, EMPTY, EMPTY, WHITE},
                                             {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
                                             {EMPTY, EMPTY, BLACK, EMPTY, EMPTY}};
  /*Création de l'instance de jeu grâce à la méthode game_new()*/
  game g = game_new(*cst, *color);
  /*Définition des contraintes attendues après la modification*/
  constraint cst1[DEFAULT_SIZE][DEFAULT_SIZE] = {
      {0, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, 1}, {-1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1}};
  /*Modification d ela contriante à la position (0 , 0)*/
  game_set_constraint(g, 0, 0, 0);
  /*Vérifier si les contraintes correspondent aux contraintes attendues contenue dans cst1*/
  for (int i = 0; i < DEFAULT_SIZE; i++) {
    for (int j = 0; j < DEFAULT_SIZE; j++) {
      if (game_get_constraint(g, i, j) != cst1[i][j]) {
        /*si les contriantes ne correspondent pas supprimer l'instance g*/
        game_delete(g);
        return false;
      }
    }
  }
  /*Supression de l'instance à la fin du test*/
  game_delete(g);
  return true;
}

/**
 * @brief Test unitaire pour la fonction game_is_wrapping().
 *
 * Cette fonction teste si la propriété d'enveloppement (wrapping) de la grille de jeu est correctement évaluée.
 *
 * @return true si le test réussit, false sinon.
 */
bool test_game_is_wrapping(void)
{
  /*Création de l'instances de jeu g grâce à la fonction game_new_empty_ext(), g est en mode wrapping, FULL*/
  game g = game_new_empty_ext(5, 6, true, FULL);
  /*Création de l'instances de jeu g2 grâce à la fonction game_new_empty_ext(), g2 est n'est pas en mode wrapping,
   * FULL*/
  game g2 = game_new_empty_ext(5, 6, false, FULL);
  /*Vérification de la valeur de la variable wrapping*/
  if (game_is_wrapping(g) == false || game_is_wrapping(g2) == true) {
    game_delete(g2);
    game_delete(g);
    return false;
  }
  /*Supression des instances à la fin du test*/
  game_delete(g2);
  game_delete(g);
  return true;
}

/**
 * @brief Test unitaire pour la fonction game_redo().
 *
 * Cette fonction teste le fonctionnement de la fonction game_redo() qui rétablit les mouvements annulés.
 *
 * @return true si le test réussit, false sinon.
 */
bool test_game_redo(void)
{
  /*Création de l'instance de jeu grâce à la focntion game_defualt()*/
  game g = game_default();
  /*Copier l'instance de jeu initial*/
  game gcopy2 = game_copy(g);
  /*On joue en blanc dans la case (0 , 0)*/
  game_play_move(g, 0, 0, WHITE);
  /*On copie le jeu parès avoir fait le mouvement*/
  game gcopy = game_copy(g);

  /*On test si le redo s'effectue correctement après un undo*/
  /*On annule le dernier coup*/
  game_undo(g);
  /*On refais le coup annulé*/
  game_redo(g);
  /*Vérifiaction entre le jeux actuel et la copie que l'on avait fait du jeu après le premier mouvement*/
  if (game_equal(g, gcopy) == false || game_equal(g, gcopy2)) {
    game_delete(gcopy2);
    game_delete(g);
    game_delete(gcopy);
    return false;
  }
  /*Supression des copies*/
  game_delete(gcopy2);
  game_delete(gcopy);

  /*On test si le redo se fait correctement après deux undo*/
  /*On joue en noir dans la case (0 , 1)*/
  game_play_move(g, 0, 1, BLACK);
  /*On copie le jeu avec le dernier mouvement*/
  game gcopy4 = game_copy(g);
  /*On joue en blanc dans la case (0 , 3)*/
  game_play_move(g, 0, 3, WHITE);
  /*On copie le jeu avec le dernier mouvement*/
  game gcopy3 = game_copy(g);
  game_undo(g);
  game_undo(g);
  game_redo(g);
  game_redo(g);
  /*Vérifiaction entre le jeux actuel et les copies que l'on avait fait du jeu après chaque mouvement*/
  if (game_equal(g, gcopy3) == false || game_equal(g, gcopy4)) {
    game_delete(gcopy4);
    game_delete(g);
    game_delete(gcopy3);
    return false;
  }
  /*On vérifie que redo ne change pas l'instance de jeu si il n'y a rien à redo*/
  game g5 = game_new_empty_ext(5, 6, true, FULL);
  game g6 = game_new_empty_ext(5, 6, true, FULL);
  game_redo(g5);
  if (!game_equal(g5, g6)) {
    game_delete(g5);
    game_delete(g6);
    return false;
  }
  /*On vérifie que si on effectue plusiquers undo puis un redo on puisse refaire des undo derrière donc que redo
  n'affecte pas la mémoire de l'historique*/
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
  game_delete(g7);

  game_delete(g5);
  game_delete(g6);
  game_delete(gcopy4);
  game_delete(g);
  game_delete(gcopy3);
  return true;
}

/**
 * @brief Test unitaire pour la fonction game_new_empty_ext().
 *
 * Cette fonction teste la création d'une nouvelle instance de jeu avec des paramètres spécifiés.
 *
 * @return true si le test réussit, false sinon.
 */
bool test_game_new_empty_ext()
{
  /*Création de l'instance de jeu grâce à la fonction game_new_empty_ext() avec l'option wrapping en true et en mode
   * ORTHO*/
  game g = game_new_empty_ext(4, 3, true, ORTHO);

  /*Vérifier si chaque case de la grille est vide est ne contient pas de contraintes*/
  for (int i = 0; i < game_nb_rows(g); i++) {
    for (int j = 0; j < game_nb_cols(g); j++) {
      if (game_get_color(g, i, j) != EMPTY || game_get_constraint(g, i, j) != -1) {
        game_delete(g);
        return false;
      }
    }
  }
  /*Vérification des propriétés de l'instance créee*/
  if (game_is_wrapping(g) != true || game_get_neighbourhood(g) != ORTHO || game_nb_cols(g) != 3 ||
      game_nb_rows(g) != 4) {
    game_delete(g);
    return false;
  }
  /*Création de l'instance de jeu grâce à la fonction game_new_empty_ext() avec l'option wrapping en false et en mode
   * FULL_EXCLUDE*/
  game g2 = game_new_empty_ext(7, 5, false, FULL_EXCLUDE);
  /*Vérification des propriétés de l'instance créee*/
  if (game_is_wrapping(g2) != false || game_get_neighbourhood(g2) != FULL_EXCLUDE || game_nb_cols(g2) != 5 ||
      game_nb_rows(g2) != 7) {
    game_delete(g2);
    game_delete(g);
    return false;
  }
  /*Suppression des instances crées*/
  game_delete(g2);
  game_delete(g);
  return true;
}

bool test_game_load(void)
{
  // game_load("test_error_load.txt");
  game g = game_new_empty_ext(4, 3, true, ORTHO);
  game_play_move(g, 0, 0, BLACK);
  game_save(g, "test_savee.txt");
  game g2 = game_load("test_savee.txt");
  game g3 = game_new_empty_ext(2, 3, false, FULL_EXCLUDE);
  game_play_move(g3, 0, 0, WHITE);
  game_save(g3, "test_saveeE.txt");
  game g4 = game_load("test_saveeE.txt");
  if (game_equal(g, g2) == false || game_equal(g3, g4) == false) {
    game_delete(g);
    game_delete(g2);
    game_delete(g3);
    game_delete(g4);
    return false;
  }
  game_delete(g);
  game_delete(g2);
  game_delete(g3);
  game_delete(g4);
  return true;
}

bool test_game_save(void)
{
  game g = game_new_empty_ext(4, 3, true, ORTHO);
  game_play_move(g, 0, 0, BLACK);
  game_save(g, "test_savee.txt");

  game g2 = game_load("test_savee.txt");
  game g3 = game_new_empty_ext(2, 3, false, FULL_EXCLUDE);
  game_play_move(g3, 0, 0, WHITE);
  game_save(g3, "test_saveeE.txt");
  game g4 = game_load("test_saveeE.txt");
  if (game_equal(g, g2) == false || game_equal(g3, g4) == false) {
    game_delete(g);
    game_delete(g2);
    game_delete(g3);
    game_delete(g4);
    return false;
  }
  game t = game_default();
  game solution = game_default_solution();

  game_save(t, "default.txt");
  game_save(solution, "solution.txt");

  game default_loaded = game_load("./default.txt");
  game solution_loaded = game_load("./solution.txt");

  if (game_won(solution_loaded) != true) {
    game_delete(g);
    game_delete(g2);
    game_delete(g3);
    game_delete(g4);
    game_delete(t);
    game_delete(default_loaded);
    game_delete(solution);
    game_delete(solution_loaded);
    return false;
  }
  game_delete(g);
  game_delete(g2);
  game_delete(g3);
  game_delete(g4);
  game_delete(t);
  game_delete(default_loaded);
  game_delete(solution);
  game_delete(solution_loaded);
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
    ok = test_dummy(argv[1]);  // test de dummy()
  else if (strcmp("game_default", argv[1]) == 0)
    ok = test_game_default();  // test de game_default()
  else if (strcmp("game_equal", argv[1]) == 0)
    ok = test_game_equal();  // test de game_equal()
  else if (strcmp("game_get_next_square", argv[1]) == 0)
    ok = test_game_get_next_square();  // test de game_get_next_square()
  else if (strcmp("game_new", argv[1]) == 0)
    ok = test_game_new();  // test de game_new()
  else if (strcmp("game_print", argv[1]) == 0)
    ok = test_game_print();  // test de game_print()
  else if (strcmp("game_set_constraint", argv[1]) == 0)
    ok = test_game_set_constraint();  // test de game_set_constraint()
  else if (strcmp("game_is_wrapping", argv[1]) == 0)
    ok = test_game_is_wrapping();  // test de game_is_wrapping()
  else if (strcmp("game_new_empty_ext", argv[1]) == 0)
    ok = test_game_new_empty_ext();  // test de game_new_empty_ext()
  else if (strcmp("game_redo", argv[1]) == 0)
    ok = test_game_redo();  // test de game_redo()
  else if (strcmp("game_get_next_square_v2", argv[1]) == 0)
    ok = v2_test_game_get_next_square();  // test de game_get_next_square()
  else if (strcmp("game_load", argv[1]) == 0)
    ok = test_game_load();  // test de game_load()
  else if (strcmp("game_save", argv[1]) == 0)
    ok = test_game_save();  // test de game_save()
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
