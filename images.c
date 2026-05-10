#include "images.h"

#include <SDL.h>
#include <SDL_image.h>
#include "window.h"
#include <string.h>
#include <dirent.h>
#include <stdio.h>

#include "debugmalloc.h"

static Kep *kepek = NULL;
static int lenKep = 0;

static SDL_Texture *ice_img = NULL;
static SDL_Texture *blokk_img = NULL;
static SDL_Texture *melt_img = NULL;
static SDL_Texture *slide_imgs[4];
static SDL_Texture *fruit_imgs[4];
static SDL_Texture *players_img;
static SDL_Texture *e_green_img;

static void addKep(Kep ezt) {
	lenKep++;
	Kep* uj = (Kep*)malloc(lenKep*sizeof(Kep));
	for(int i = 0; i <lenKep-1; i++) uj[i] = kepek[i];
	uj[lenKep-1] = ezt;
	free(kepek);
	kepek = uj;
}

void kep_init() {
	DIR *d = opendir("src");
	if(d == NULL) {
		printf("Nem sikerult megnyitni a mappat: src: %s\n", IMG_GetError());
	} else {
		lenKep = 0;
		struct dirent *dir;
		///képek beolvasása
		while((dir = readdir(d)) != NULL) {
			if(strcmp(dir->d_name, ".") == 0 || strcmp(dir->d_name, "..") == 0) continue;
			Kep temp;
			strcpy(temp.forr, dir->d_name);
			char target[61] = "src/";
			strcat(target, dir->d_name);
			temp.img =IMG_LoadTexture(getRen(), target);
//			printf("\n%s\n", target);
			if(temp.img == NULL) {
				printf("Nem sikerult megnyitni a kepet %s\n", IMG_GetError());
			} else {
				addKep(temp);

				///képek lementése direkt változókba
				if(strcmp("ice.png", dir->d_name) == 0 && ice_img == NULL) ice_img = temp.img;
				if(strcmp("blokk.png", dir->d_name) == 0 && blokk_img == NULL) blokk_img = temp.img;
				if(strcmp("melt.png", dir->d_name) == 0 && melt_img == NULL) melt_img = temp.img;
				if(strcmp("1_slide.png", dir->d_name) == 0 || strcmp("2_slide.png", dir->d_name) == 0 ||
					strcmp("3_slide.png", dir->d_name) == 0 || strcmp("4_slide.png", dir->d_name) == 0)
						slide_imgs[dir->d_name[0]-'1'] = temp.img;
				if(dir->d_name[0] == 'f')  {
						fruit_imgs[dir->d_name[1]-'0']=temp.img;
				}
				if(strcmp( dir->d_name, "players78.png") == 0) {
					players_img = temp.img;
				}
				if(strcmp(dir->d_name, "e_green.png") == 0) {
					e_green_img = temp.img;
				}

			}
		}





	}
	closedir(d);
}

void freeKepek() {
	for(int i = 0; i < lenKep; i++)
		SDL_DestroyTexture( kepek[i].img);
	free(kepek);
	kepek = NULL;
}

SDL_Texture *getKep(char *target) {
	for(int i = 0; i < lenKep; i++) {
		if(strcmp(target, kepek[i].forr) == 0) return kepek[i].img;
	}
	printf("Nincs ilyen kep");
	return NULL;
}

SDL_Texture *getKepIndex(int i) {
	if(i >= lenKep) {printf("nine ilyen"); return NULL;}
	return kepek[i].img;
}

///képek elõhívása a változókból
SDL_Texture *getIceImg() {
	return ice_img;
}
SDL_Texture *getBlokkImg() {
	return blokk_img;
}
SDL_Texture *getMeltImg() {
	return melt_img;
}
SDL_Texture *getSlideImg(int index) {
	return slide_imgs[index];
}
SDL_Texture *getFruitImg(int index) {
	return fruit_imgs[index];
}
SDL_Texture *getPlayersImg() {
	return players_img;
}
SDL_Texture *getGreenImg() {
	return e_green_img;
}

