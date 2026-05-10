#include <SDL.h>
#include <SDL2_gfxPrimitives.h>
#include <SDL_ttf.h>
#include "window.h"

//!********************************************************************************************************************************************************
//!-------------------------------------------------------------------WINDOW-------------------------------------------------------------------------------
//!********************************************************************************************************************************************************

const int WIDTH = 800;
const int HEIGHT = 900;
const char *TITLE = "Bad Ice Cream";

const double deltatime = 20;


static SDL_Window *window;
static SDL_Renderer *renderer;

SDL_Renderer *getRen() {
	return renderer;
}


void sdl_init() {
    if (SDL_Init(SDL_INIT_EVERYTHING) < 0) {
        SDL_Log("Nem indithato az SDL: %s", SDL_GetError());
        exit(1);
    }
    window = SDL_CreateWindow(TITLE, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WIDTH, HEIGHT, 0);
    if (window == NULL) {
        SDL_Log("Nem hozhato letre az ablak: %s", SDL_GetError());
        exit(1);
    }
    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_SOFTWARE);
    if (renderer == NULL) {
        SDL_Log("Nem hozhato letre a megjelenito: %s", SDL_GetError());
        exit(1);
    }
    SDL_RenderClear(renderer);

	TTF_Init();

}

Uint32 idozito(Uint32 ms, void *param) {
    SDL_Event ev;
    ev.type = SDL_USEREVENT;
    SDL_PushEvent(&ev);
    return ms;
}

