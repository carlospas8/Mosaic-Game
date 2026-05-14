// SDL2 Demo by aurelien.esnard@u-bordeaux.fr

#include "model.h"

#include <SDL.h>
#include <SDL_image.h>  // required to load transparent texture from PNG
#include <SDL_ttf.h>    // required to use TTF fonts
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_struct.h"
#include "game_tools.h"

/* **************************************************************** */

struct Env_t {
  // texture des objets
  SDL_Texture* background;
  SDL_Texture* text;
  SDL_Texture* pos;
  // positionnement des objets
  int pos_x, pos_y;
  // booléen de décision
  bool click;
  bool left;
  bool right;
  bool restart;
  bool fenetre;
  bool save;
  bool solve;
  bool load;
  // variable du jeu
  game g;
  int rows;
  int cols;
  int* tab;
};
/*Initialise le nombre de colonne et de ligne du jeu ainsi que le tableau associé*/
void init_env(Env* env)
{
  env->rows = game_nb_rows(env->g);
  env->cols = game_nb_cols(env->g);
  printf("rows : %d,cols : %d", env->rows, env->cols);
  for (int i = 0; i < env->rows * env->cols; i++) {
    env->tab[i] = 0;
  }
}
/* **************************************************************** */

Env* init(SDL_Window* win, SDL_Renderer* ren, int argc, char* argv[])
{
  /*Initialisation des éléments de la fenêtre et du jeu*/
  game g = game_new_empty_ext(3, 5, true, FULL);
  Env* env = malloc(sizeof(struct Env_t));
  env->tab = malloc(game_nb_cols(g) * game_nb_rows(g) * sizeof *env->tab);
  env->g = g;

  /* récupération de la taille de la fenêtre */
  int w, h;
  SDL_GetWindowSize(win, &w, &h);

  /* initialisation des positions */
  env->pos_x = 0;
  env->pos_y = 0;

  /* Initialisation du fond avec une image PNG */
  env->background = IMG_LoadTexture(ren, BACKGROUND);

  if (!env->background) ERROR("IMG_LoadTexture: %s\n", BACKGROUND);

  /* init mario texture from PNG image */
  env->pos = IMG_LoadTexture(ren, MORGANE);
  if (!env->pos) ERROR("IMG_LoadTexture: %s\n", MORGANE);

  /* Initialisation à false des booléens de décision*/
  env->click = false;
  env->left = false;
  env->right = false;
  env->fenetre = false;
  env->save = false;
  env->load = false;
  env->solve = false;

  // A effacer
  SDL_Color color = {0, 0, 255, 255}; /* blue color in RGBA */
  TTF_Font* font = TTF_OpenFont(FONT, FONTSIZE);
  if (!font) ERROR("TTF_OpenFont: %s\n", FONT);
  TTF_SetFontStyle(font, TTF_STYLE_BOLD);                                   // TTF_STYLE_ITALIC | TTF_STYLE_NORMAL
  SDL_Surface* surf = TTF_RenderText_Blended(font, "Hello World!", color);  // blended rendering for ultra nice text
  env->text = SDL_CreateTextureFromSurface(ren, surf);
  SDL_FreeSurface(surf);
  TTF_CloseFont(font);

  SDL_ShowSimpleMessageBox(
      SDL_MESSAGEBOX_INFORMATION, "Information",
      "You can play with the mouse or with the keyboard\n\n"
      "How to Play:\n"
      "According to Simon Tatham's Portable Puzzle Collection, you are given a grid of squares which you must color "
      "black or white. \n"
      "Some squares contain clue numbers. Each clue tells you the number of black squares in the 3×3 region "
      "surrounding the clue - "
      "including the clue square itself. \n"
      "So, to play this game, you have to choose the white or black color of each "
      "square to fill in all the grid. \n"
      "For example, if an empty cell contains the number 0, then the 3x3 neighborhood must be white. Similarly, if a "
      "square contains the number 9, "
      "the 3x3 neighborhood will be black.\nMoreover, our default game will be a square grid of size 5x5.\n\n"
      "To play with the keyboard:\n"
      "Press 'r' to restart.\n"
      "Press 's' to solve.\n"
      "Press '↑' to save.\n"
      "Press '↓' to load an easy 2x2 game to practice.\n"
      "Press '←' to undo.\n"
      "Press '→' to redo.",
      win);

  return env;
}

/* **************************************************************** */
/*FONCTION STATIC*/
/* **************************************************************** */
/*Focntion qui permet de mettre à jour les couleurs de la grille*/
static void coloriage(Env* env, game g)
{
  for (int i = 0; i < env->rows; i++) {
    for (int j = 0; j < env->cols; j++) {
      if (game_get_color(g, i, j) == WHITE) {
        env->tab[j + i * env->rows] = 1;
      } else if (game_get_color(g, i, j) == BLACK) {
        env->tab[j + i * env->rows] = 2;
      } else {
        env->tab[j + i * env->rows] = 0;
      }
    }
  }
}
/* Fonction qui permet de undo un coup*/
static void undo(Env* env, game g)
{
  game_undo(g);
  coloriage(env, g);
}
/* Fonction qui permet de redo un coup*/
static void redo(Env* env, game g)
{
  game_redo(g);
  coloriage(env, g);
}
/*Fonction qui permet de relancer la partie en cours*/
static void restart(Env* env, game g)

{
  game_restart(g);
  coloriage(env, g);
}

/* Fonction qui permet de sauvegarder d'une partie*/
static void save(Env* env, game g) { game_save(g, "saved_game.txt"); }

/*Fonction qui permet de résoudre la partie en cours*/
static void solve(Env* env, game g)
{
  game_solve(g);
  coloriage(env, g);
}

/*Fonction qui permet de charger un jeu*/
static void load(Env* env, game g)
{
  env->g = game_load("game_2x2.txt");
  init_env(env);
}

/* Fonction pour récupérer et écrire une contrainte*/
static void write_constraint(Env* env, SDL_Renderer* ren, TTF_Font* font, SDL_Color color, int constraint, int j, int i,
                             int taille_grille, int pt_depart_x, int pt_depart_y)
{
  char texte[env->rows * env->cols];
  sprintf(texte, "%d", constraint);
  SDL_Surface* surf = TTF_RenderText_Blended(font, texte, color);
  env->text = SDL_CreateTextureFromSurface(ren, surf);
  SDL_FreeSurface(surf);
  SDL_Rect rect;
  SDL_QueryTexture(env->text, NULL, NULL, &rect.w, &rect.h);
  rect.x = j * (taille_grille / env->cols) + pt_depart_x + (int)(0.45 * (taille_grille / env->cols));
  rect.y = i * (taille_grille / env->rows) + pt_depart_y + 5 + (int)(0.35 * (taille_grille / env->rows));
  SDL_RenderCopy(ren, env->text, NULL, &rect);
}

/*Fonction qui écrit le "text" sur la page */
static void write_button(Env* env, SDL_Renderer* ren, TTF_Font* font, SDL_Color color, const char* text, int j, int i)
{
  char texte[env->rows * env->cols];
  sprintf(texte, "%s", text);
  SDL_Surface* surf = TTF_RenderText_Blended(font, texte, color);
  env->text = SDL_CreateTextureFromSurface(ren, surf);
  SDL_FreeSurface(surf);
  SDL_Rect rect;
  SDL_QueryTexture(env->text, NULL, NULL, &rect.w, &rect.h);
  rect.x = j;
  rect.y = i;
  SDL_RenderCopy(ren, env->text, NULL, &rect);
}

/* **************************************************************** */
/* **************************************************************** */

void render(SDL_Window* win, SDL_Renderer* ren, Env* env)
{
  // SDL_Rect rect;
  int w, h;
  SDL_GetWindowSize(win, &w, &h);

  /* render background texture */
  SDL_RenderCopy(ren, env->background, NULL, NULL);

  // on récupère le minimum entre 60% de la hauteur et 60% de la largeur de la fenêtre
  int taille_grille = ((int)(0.6 * w) < (int)(0.6 * h)) ? (int)(0.6 * w) : (int)(0.6 * h);
  int pt_depart_x = (int)(0.5 * w - 0.5 * taille_grille);
  int pt_depart_y = (int)(0.15 * h);

  /*si flèche de gauche ou undo selectionné alors undo le dernier coup */
  if (env->left) {
    undo(env, env->g);
    env->left = false;
  }
  /*si flèche de droite ou redo selectionné alors redo le dernier coup */
  if (env->right) {
    redo(env, env->g);
    env->right = false;
  }
  /*si la touche r ou restart selectionné alors restart la partie */
  if (env->restart) {
    restart(env, env->g);
    env->restart = false;
  }
  /*si la touche s ou save selectionné alors sauvergarde de la partie */
  if (env->save) {
    save(env, env->g);
    env->save = false;
  }
  if (env->load) {
    load(env, env->g);
    env->load = false;
  }
  if (env->solve) {
    solve(env, env->g);
    env->solve = false;
  }
  /* Si la valeur dans le tableau tab est :
        1 on colorie la case en blanc
        2 on colorie la case en noir */
  for (int i = 0; i < env->rows * env->cols; i++) {
    if (env->tab[i] == 1) {
      SDL_SetRenderDrawColor(ren, 255, 255, 255, SDL_ALPHA_OPAQUE / 168);  // BLANC
      SDL_Rect rect = {(int)(i % env->rows * (taille_grille / env->cols)) + pt_depart_x,
                       (int)(i / env->rows * (taille_grille / env->rows)) + pt_depart_y, (taille_grille / env->cols),
                       (taille_grille / env->rows)};
      SDL_RenderFillRect(ren, &rect);
    } else if (env->tab[i] == 2) {
      SDL_SetRenderDrawColor(ren, 0, 0, 0, SDL_ALPHA_OPAQUE / 168);  // NOIR
      SDL_Rect rect = {(int)(i % env->rows * (taille_grille / env->cols)) + pt_depart_x,
                       (int)(i / env->rows * (taille_grille / env->rows)) + pt_depart_y, (taille_grille / env->cols),
                       (taille_grille / env->rows)};
      SDL_RenderFillRect(ren, &rect);
    }
  }
  /* Si un clic souris est détecter*/
  if (env->click == true) {
    // Si la couleur de la case cliquer est noir ou empty on change la valeur de tab[i] en 1
    if (game_get_color(env->g, env->pos_y, env->pos_x) == BLACK ||
        game_get_color(env->g, env->pos_y, env->pos_x) == EMPTY) {
      game_play_move(env->g, env->pos_y, env->pos_x, WHITE);
      env->tab[env->pos_x + env->rows * env->pos_y] = 1;
    } else {  // Sinon changer la valeur de tab[i] en 2
      game_play_move(env->g, env->pos_y, env->pos_x, BLACK);
      // SDL_Rect rect = {(int)(env->pos_x * (taille_grille / env->cols)), (int)(env->pos_y * (taille_grille /
      // env->rows)),taille_grille / env->cols, (taille_grille / env->rows)};
      env->tab[env->pos_x + env->rows * env->pos_y] = 2;
    }
    env->click = false;
  }

  // Création de la grille de jeu
  SDL_SetRenderDrawColor(ren, 255, 0, 0, SDL_ALPHA_OPAQUE / 2); /* red */
  // boucle pour les lignes
  for (int i = 0; i < env->rows + 1; i++) {
    SDL_RenderDrawLine(ren, pt_depart_x, pt_depart_y + i * (taille_grille) / env->rows, pt_depart_x + taille_grille,
                       pt_depart_y + i * (taille_grille) / env->rows);
  }
  // boucle pour les colonnes
  for (int i = 0; i < env->cols + 1; i++) {
    SDL_RenderDrawLine(ren, pt_depart_x + i * (taille_grille) / env->cols, pt_depart_y,
                       pt_depart_x + i * (taille_grille) / env->cols, pt_depart_y + taille_grille);
  }

  /*Paramètre d'écriture*/
  SDL_Color color;
  SDL_Color color_text = {255, 255, 255, 255};  // Couleur blanc en RGBA
  SDL_Color color_normal = {0, 0, 255, 255};    // Couleur bleue en RGBA
  SDL_Color color_erreur = {255, 0, 0, 255};    // Couleur rouge en RGBA
  TTF_Font* font = TTF_OpenFont(FONT, FONTSIZE);
  if (!font) ERROR("TTF_OpenFont: %s\n", FONT);
  TTF_SetFontStyle(font, TTF_STYLE_BOLD);

  for (int i = 0; i < env->rows; i++) {
    for (int j = 0; j < env->cols; j++) {
      color = color_normal;
      // récupération de la contrainte aux coordonées (i,j) de la grille
      int constraint = game_get_constraint(env->g, i, j);
      if (constraint != -1) {
        if (game_get_status(env->g, i, j) == ERROR) {
          color = color_erreur;
        }
        write_constraint(env, ren, font, color, constraint, j, i, taille_grille, pt_depart_x, pt_depart_y);
      }
    }
  }
  int bas_grille_x = pt_depart_x;
  int bas_grille_y = pt_depart_y + taille_grille;
  if (game_won(env->g)) {
    write_button(env, ren, font, color_text, "Sucess, game won !", pt_depart_x + 20, pt_depart_y - 70);
  } else {
    // Création des boutons
    // bouton undo
    write_button(env, ren, font, color, "undo", bas_grille_x + 0.07 * taille_grille,
                 bas_grille_y + 0.07 * taille_grille);
    // bouton redo
    write_button(env, ren, font, color, "redo", bas_grille_x + 0.6 * taille_grille,
                 bas_grille_y + 0.07 * taille_grille);
    // bouton save
    write_button(env, ren, font, color, "save", bas_grille_x + 0.6 * taille_grille,
                 bas_grille_y + 0.18 * taille_grille);
    // bouton solve
    write_button(env, ren, font, color, "solve", bas_grille_x + 0.07 * taille_grille,
                 bas_grille_y + 0.29 * taille_grille);
    // bouton load
    write_button(env, ren, font, color, "load", bas_grille_x + 0.6 * taille_grille,
                 bas_grille_y + 0.29 * taille_grille);
  }
  // bouton restart
  write_button(env, ren, font, color, "restart", bas_grille_x + 0.07 * taille_grille,
               bas_grille_y + 0.18 * taille_grille);
}

/* **************************************************************** */

bool process(SDL_Window* win, SDL_Renderer* ren, Env* env, SDL_Event* e)
{
  int w, h;
  SDL_GetWindowSize(win, &w, &h);
  int taille_grille = ((int)(0.6 * w) < (int)(0.6 * h)) ? (int)(0.6 * w) : (int)(0.6 * h);
  int pt_depart_x = (int)(0.5 * w - 0.5 * taille_grille);  // coordonée de départ de la grille x
  int pt_depart_y = (int)(0.15 * h);                       // coordonée de départ de la grille y
  int bas_grille_x = pt_depart_x;
  int bas_grille_y = pt_depart_y + taille_grille;
  /* generic events */
  if (e->type == SDL_QUIT) {
    return true;
  }
/* Android events */
#ifdef __ANDROID__
  else if (e->type == SDL_FINGERDOWN) {
    env->pos_x = e->tfinger.x * w; /* tfinger.x, normalized in [0..1] */
    env->pos_y = e->tfinger.y * h; /* tfinger.y, normalized in [0..1] */
  }
/* other events */
#else
  else if (e->type == SDL_MOUSEBUTTONDOWN) {
    SDL_Point mouse;
    SDL_GetMouseState(&mouse.x, &mouse.y);
    // detection du clic sur le mot "restart", présent tout le temps
    if (mouse.x >= bas_grille_x + 0.07 * taille_grille && mouse.x <= bas_grille_x + 0.07 * taille_grille + 115 &&
        mouse.y >= bas_grille_y + 0.18 * taille_grille && mouse.y <= bas_grille_y + 0.18 * taille_grille + 50) {
      env->restart = true;
    }
    if (!game_won(env->g)) {
      if (mouse.x >= pt_depart_x && mouse.x <= taille_grille + pt_depart_x && mouse.y >= pt_depart_y &&
          mouse.y <= taille_grille + pt_depart_y) {
        env->pos_x = (int)((mouse.x - pt_depart_x) / (taille_grille / env->cols));
        printf("x : %d\n", env->pos_x);
        env->pos_y = (int)((mouse.y - pt_depart_y) / (taille_grille / env->rows));
        printf("y : %d\n", env->pos_y);
        env->click = true;
      }
      // detection du clic sur le mot "undo"
      if (mouse.x >= bas_grille_x + 0.07 * taille_grille && mouse.x <= bas_grille_x + 0.07 * taille_grille + 100 &&
          mouse.y >= bas_grille_y + 0.07 * taille_grille && mouse.y <= bas_grille_y + 0.07 * taille_grille + 50) {
        env->left = true;
      }
      // detection du clic sur le mot "redo"
      if (mouse.x >= bas_grille_x + 0.6 * taille_grille && mouse.x <= bas_grille_x + 0.6 * taille_grille + 100 &&
          mouse.y >= bas_grille_y + 0.07 * taille_grille && mouse.y <= bas_grille_y + 0.07 * taille_grille + 50) {
        env->right = true;
      }
      // detection du clic sur le mot "save"
      if (mouse.x >= bas_grille_x + 0.6 * taille_grille && mouse.x <= bas_grille_x + 0.6 * taille_grille + 100 &&
          mouse.y >= bas_grille_y + 0.18 * taille_grille && mouse.y <= bas_grille_y + 0.18 * taille_grille + 50) {
        env->save = true;
      }
      // detection du clic sur le mot "solve"
      if (mouse.x >= bas_grille_x + 0.07 * taille_grille && mouse.x <= bas_grille_x + 0.07 * taille_grille + 105 &&
          mouse.y >= bas_grille_y + 0.29 * taille_grille && mouse.y <= bas_grille_y + 0.29 * taille_grille + 50) {
        env->solve = true;
      }
      // detection du clic sur le mot "load"
      if (mouse.x >= bas_grille_x + 0.6 * taille_grille && mouse.x <= bas_grille_x + 0.6 * taille_grille + 100 &&
          mouse.y >= bas_grille_y + 0.29 * taille_grille && mouse.y <= bas_grille_y + 0.29 * taille_grille + 50) {
        env->load = true;
      }
    }

  } else if (e->type == SDL_KEYDOWN && !game_won(env->g)) {
    switch (e->key.keysym.sym) {
      case SDLK_LEFT:
        env->left = true;
        break;
      case SDLK_RIGHT:
        env->right = true;
        break;
      case SDLK_r:
        env->restart = true;
        break;
      case SDLK_UP:
        env->save = true;
        break;
      case SDLK_DOWN:
        env->load = true;
        break;
      case SDLK_s:
        env->solve = true;
        break;
    }
  }
#endif

  return false;
}

/* **************************************************************** */

void clean(SDL_Window* win, SDL_Renderer* ren, Env* env)
{
  SDL_DestroyTexture(env->background);
  game_delete(env->g);
  free(env->tab);
  free(env);
}

/* **************************************************************** */
