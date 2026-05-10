#include <SDL.h>
#include <SDL2_gfxPrimitives.h>
#include <math.h>
#include <stdlib.h>

#include <stdio.h>
#include <stdbool.h>

#include "window.h"
#include "functions.h"
#include "images.h"

#include "map.h"
#include "objects.h"
#include "entity.h"

#include "scenes.h"

#include <time.h>


//********************************************************************************************************************************************************
//---------------------------------------------------------------------MAIN-------------------------------------------------------------------------------
//********************************************************************************************************************************************************

int main(int argc, char *argv[]) {
    sdl_init();
    SDL_TimerID ido = SDL_AddTimer(deltatime, idozito, NULL);
    SDL_Event event;

    kep_init();
    scenes_init();

    srand(time(0));

	Scenes scene = MAIN_MENU;

    Palya palya = {.ini = false};



    bool quit = false;

//	boxColor(getRen(), 10, 10, 30, 30, 0xFF0000FF);



    while(!quit) {
        SDL_WaitEvent(&event);

		allScene(&scene, event, &palya);

        SDL_RenderPresent(getRen());

        if(event.type == SDL_QUIT) quit = true;


    }


	/// a foglalt tömbök felszabadítása
	freePlayers();
	freeEnemys();
	freeIces();


	freeTemp('t');
	freeTemp('h');
	freeTemp('l');
	freeTemp('b');

	freePalya(&palya);
	freeKepek();
    SDL_RemoveTimer(ido);
    SDL_Quit();



    return 0;
}
