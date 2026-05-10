#include <SDL.h>
#include <SDL2_gfxPrimitives.h>

#ifndef WINDOW_H_INCLUDED
#define WINDOW_H_INCLUDED



extern const int WIDTH;
extern const int HEIGHT;
extern const char *TITLE;

extern const double deltatime;

//!--- a lokális megjelenítõz meghívhatóvá teszi mindenhol
SDL_Renderer *getRen();

//!--- lekéri az eventet
SDL_Event *getEv();

//!--- SDL inicializálása (paraméterek staticok)
void sdl_init();

//!--- létrehozza az userevneteket ms-ként
Uint32 idozito(Uint32 ms, void *param);


#endif // WINDOW_H_INCLUDED
