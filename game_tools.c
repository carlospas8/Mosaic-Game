#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "game.h"
#include "game_aux.h"
#include "game_struct.h"

game game_load(char* filename)
{
  FILE* f = fopen(filename, "r");
  if (f == NULL) {
    printf("pas ouverture\n");
    exit(EXIT_FAILURE);
  }
  char tmp_cons, tmp_col;
  int nb_rows, nb_cols, wrapping, neigh;

  if (fscanf(f, "%d %d %d %d", &nb_rows, &nb_cols, &wrapping, &neigh) != 4) {
    printf("Erreur de lecture");
  }
  fgetc(f);
  color col[nb_rows * nb_cols];
  constraint con[nb_rows * nb_cols];
  for (int i = 0; i < nb_rows; i++) {
    for (int j = 0; j < nb_cols; j++) {
      fscanf(f, "%c", &tmp_cons);
      fscanf(f, "%c", &tmp_col);
      if (tmp_cons == '-') {
        con[j + (i * nb_cols)] = -1;
      } else {
        con[j + (i * nb_cols)] = tmp_cons - '0';
      }
      if (tmp_col == 'e') {
        col[j + (i * nb_cols)] = EMPTY;
      } else if (tmp_col == 'w') {
        col[j + (i * nb_cols)] = WHITE;
      } else {
        col[j + (i * nb_cols)] = BLACK;
      }
    }

    fgetc(f);
  }
  game g = game_new_ext(nb_rows, nb_cols, con, col, wrapping, neigh);
  fclose(f);
  return g;
}

void game_save(cgame g, char* filename)
{
  // vérification courantes
  if (g == NULL || filename == NULL) {
    exit(EXIT_FAILURE);
  }
  FILE* f = fopen(filename, "w");
  if (f == NULL) {
    exit(EXIT_FAILURE);
  }
  // écriture des contraintes sur la première ligne du fichier
  fprintf(f, "%d %d %d %d\n", game_nb_rows(g), game_nb_cols(g), g->wrapping, g->neigh);
  // tableau stockant les lettres associées aux couleurs
  char tab[] = {'e', 'w', 'b'};
  // passage sur chaque case du tableau pour écrire la contrainte et la couleur dans le fichier
  for (int i = 0; i < game_nb_rows(g); i++) {
    for (int j = 0; j < game_nb_cols(g); j++) {
      if (game_get_constraint(g, i, j) == -1) {
        fprintf(f, "-%c", tab[game_get_color(g, i, j)]);
      } else {
        fprintf(f, "%d%c", game_get_constraint(g, i, j), tab[game_get_color(g, i, j)]);
      }
    }
    fprintf(f, "\n");
  }
  fclose(f);
}

static bool check(game g, uint len)
/*Vérifie si le statut de la case courante est en error*/
{
  if (game_get_status(g, len / game_nb_rows(g), len % game_nb_cols(g)) == ERROR) {
    return true;
  }
  return false;
}

typedef struct {
  game g;
  bool solved;
} GameSolution;

static GameSolution solve_aux(game g, uint len, int* count)
{
  GameSolution result;
  result.solved = false;

  if (*count == 1) {
    result.g = g;
    return result;
  }

  // stop recursive calls
  if (len == game_nb_cols(g) * game_nb_rows(g)) {
    if (game_won(g)) {
      result.g = game_copy(g);
      *count = 1;
      result.solved = true;
      return result;
    }
    result.g = g;
    return result;
  }

  // extend current word recursively with value 0 at position pos
  game_play_move(g, len / (game_nb_rows(g)), len % game_nb_cols(g), WHITE);
  if (!check(g, len)) {
    result = solve_aux(g, len + 1, count);
    if (result.solved) return result;
  }
  game_undo(g);

  // extend current word recursively with value 1 at position pos
  game_play_move(g, len / (game_nb_rows(g)), len % game_nb_cols(g), BLACK);
  if (!check(g, len)) {
    result = solve_aux(g, len + 1, count);
    if (result.solved) return result;
  }
  game_undo(g);

  return result;
}

bool game_solve(game g)
{
  GameSolution solution = solve_aux(g, 0, &(int){0});
  if (!solution.solved) return false;

  game_print(solution.g);
  game_delete(solution.g);
  return true;
}

static int solutions_aux(game g, uint len)
{
  // Arrêtez les appels récursifs si toutes les cases ont été explorées
  if (len == game_nb_cols(g) * game_nb_rows(g)) {
    if (game_won(g)) {
      // Si le jeu est gagné, retournez 1
      return 1;
    }
    // Sinon, retournez 0
    return 0;
  }

  int total_solutions = 0;

  // extend current word recursively with value 0 at position pos
  game_play_move(g, len / (game_nb_cols(g)), len - (len / (game_nb_cols(g))) * game_nb_cols(g), WHITE);
  if (!check(g, len)) {
    total_solutions += solutions_aux(g, len + 1);
  }
  game_undo(g);

  // extend current word recursively with value 1 at position pos
  game_play_move(g, len / (game_nb_cols(g)), len - (len / (game_nb_cols(g))) * game_nb_cols(g), BLACK);
  if (!check(g, len)) {
    total_solutions += solutions_aux(g, len + 1);
  }
  game_undo(g);

  return total_solutions;
}

uint game_nb_solutions(cgame g)
{
  // Appelez solve_aux pour compter le nombre de solutions
  game g2 = game_copy(g);
  uint nb_solutions = solutions_aux(g2, 0);

  game_delete(g2);
  return nb_solutions;
}

// uint game_nb_solutions(cgame g)
// {
//   game g2 = game_copy(g);
//   uint len = 0;
//   uint count = 0;
//   solutions_aux(g2, len, &count);
//   printf("Solutions: %u\n", count);
//   game_delete(g2);
//   return count;
// }
