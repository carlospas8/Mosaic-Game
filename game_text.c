#include <stdio.h>
#include <stdlib.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_struct.h"
#include "game_tools.h"

int main(int argc, char* argv[])
{
  game g;
  if (argc == 2) {
    // Si un argument est fourni, chargez le jeu depuis le fichier spécifié
    g = game_load(argv[1]);
  } else {
    // Sinon, utilisez le jeu par défaut
    g = game_default();
    // g = game_new_empty_ext(5, 5, false, FULL);
    // game_set_constraint(g, 2, 2, 1);
  }
  // game_solve(g);
  game_nb_solutions(g);
  game_print(g);
  while (game_won(g) == false) {
    printf(" ? [h for help]\n");
    for (int i = 0; i < g->nb_rows; i++) {
      for (int j = 0; j < g->nb_cols; j++) {
        if (game_get_status(g, i, j) == ERROR) {
          fprintf(stderr, "%d Erreur sur la case(%d,%d)!\n", SATISFIED, i, j);
        }
      }
    }
    char c;
    scanf(" %c", &c);
    int i;
    int j;
    if (c == 'h') {
      printf("action : help \n");
      printf("- press 'w <i> <j> ' to set square (i,j) white\n");
      printf("- press 'b <i> <j> ' to set square (i,j) black\n");
      printf("- press 'e <i> <j> ' to set square (i,j) empty\n");
      printf("- press 'z' to undo\n");
      printf("- press 'y' to redo\n");
      printf("- press 'r' to restart\n");
      printf("- press 'q' to quit\n");
      printf("- press 's' <filename> to save game in file <filename>\n");

    } else {
      if (c == 'r') {
        game_restart(g);
      } else if (c == 'q') {
        printf("shame !\n");
        return EXIT_SUCCESS;
      } else if (c == 'z') {
        game_undo(g);
      } else if (c == 'y') {
        game_redo(g);
      } else if (c == 's') {
        char filename[256];
        scanf(" %255s", filename);
        game_save(g, filename);
      } else if ((c == 'w') || (c == 'b') || (c == 'e')) {
        scanf(" %d %d", &i, &j);
        if ((i >= 0) && (i <= g->nb_rows) && (j >= 0) && (j <= g->nb_cols)) {
          if (c == 'w') {
            game_play_move(g, i, j, WHITE);
          } else if (c == 'b') {
            game_play_move(g, i, j, BLACK);
          } else if (c == 'e') {
            game_play_move(g, i, j, EMPTY);
          }
        }
      }
    }
    game_print(g);
  }
  if (game_won(g) == true) {
    printf("congratulation !\n");
  }
  game_print(g);
  return EXIT_SUCCESS;
}
