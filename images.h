#ifndef IMAGES_H_INCLUDED
#define IMAGES_H_INCLUDED

#include <SDL.h>

typedef struct Kep {
	char forr[61];
	SDL_Texture *img;
} Kep;

void kep_init();

void freeKepek();

SDL_Texture *getKep(char *target);

SDL_Texture *getKepIndex(int i);


//!--- az egyes képek direkt címeit adja
SDL_Texture *getIceImg();
SDL_Texture *getBlokkImg();
SDL_Texture *getMeltImg();
SDL_Texture *getSlideImg(int index);
SDL_Texture *getFruitImg(int index);
SDL_Texture *getPlayersImg();
SDL_Texture *getGreenImg();



#endif // IMAGES_H_INCLUDED
