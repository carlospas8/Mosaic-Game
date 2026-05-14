#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "game.h"
#include "game_aux.h"
#include "game_struct.h"
#include "game_tools.h"

void save_solutions(uint sol, char* filename)
{
  FILE* f = fopen(filename, "w");
  if (f == NULL) {
  }
  fprintf(f, "%u\n", sol);
  fclose(f);
}

int main(int argc, char* argv[])
{
  game g = NULL;
  if (argc == 3) {
    // Si un argument est fourni, chargez le jeu depuis le fichier spécifié
    g = game_load(argv[2]);
    if (argv[1][0] == '-' && argv[1][1] == 's') {
      if (!game_solve(g)) {
        game_delete(g);
        return EXIT_FAILURE;
      }
    }
    if (argv[1][0] == '-' && argv[1][1] == 'c') {
      uint result = game_nb_solutions(g);
      printf("%u\n", result);
    }
  } else if (argc == 4) {
    // Sinon, utilisez le jeu par défaut
    g = game_load(argv[2]);
    if (argv[1][0] == '-' && argv[1][1] == 's') {
      if (!game_solve(g)) {
        game_delete(g);
        return EXIT_FAILURE;
      } else {
        game_save(g, argv[3]);
      }
    }
    game_save(g, argv[3]);
    if (argv[1][0] == '-' && argv[1][1] == 'c') {
      save_solutions(game_nb_solutions(g), argv[3]);
    }
  } else {
    game_delete(g);
    return EXIT_FAILURE;
  }
  game_delete(g);
}