#ifndef SCENES_H_INCLUDED
#define SCENES_H_INCLUDED

#include "SDL.h"
#include "SDL2_gfxPrimitives.h"
#include "map.h"

#include "interface.h"

/**
Itt szerepelnek az egyes jelenetek leírásai
**/


typedef enum Scenes {
	MAIN_MENU,
	//!play
		SINGLE_MULTI_PLAYER,
		CHOOSE_FLAVOUR,
		CHOOSE_LEVEL,
		GAME,
	//!scores - dicsõséglista
		SCORES,
		ADD_SCORE,
	//!help - irányítással kapcsolatos információk
		HELP,


		TEST
} Scenes;

typedef struct Scene {
	Elem *tomb;
} Scene;

//!--- felszabadítja a játék közben vagy inicializálásnál foglalt jelenetek memóriáit
void freeTemp(char mihez);

//!--- visszatér a játékosok számával
int getMulti();

//!--- a scene változó értékének megfelelően jeleníti meg a jeleneteket
void allScene(Scenes *scene, SDL_Event event, Palya *palya);

//!--- a játék indítása előtt a szükséges adatokat inicializálja
void scenes_init();

//!--- az egyes jelenetek működésének leírása

void scenes_GAME(Scenes *scene, SDL_Event e, Palya *palya);

void scenes_SINGLE_MULTI_PLAYER(Scenes *scene, SDL_Event e, Palya *palya);

void scenes_CHOOSE_LEVEL(Scenes *scene, SDL_Event e, Palya *palya);

void scenes_SCORES(Scenes *scene, SDL_Event e, Palya *palya);

void scenes_ADD_SCORE(Scenes *scene, SDL_Event e, Palya *palya);

void scenes_MAIN_MENU(Scenes *scene, SDL_Event event, Palya *palya);


#endif // SCENES_H_INCLUDED
