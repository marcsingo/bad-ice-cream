#include "interface.h"

#include <stdio.h>
#include "window.h"

#include <stdbool.h>
#include <string.h>

#include <SDL.h>
#include <SDL2_gfxPrimitives.h>
#include <SDL_image.h>
#include <SDL_ttf.h>

#include "images.h"

const int c_bezs = 0xF8F2E2ff;
const int c_barna = 0x553B02ff;
const int c_hatterkek = 0xEFFCFDff;
const int c_bkek = 0x67a9d7ff;
const int c_vbarna = 0xA67711ff;

void write(char *text, int s, Vector2 p1, Vector2 p2, int r, int g, int b) {
	if(text == NULL || strcmp(text, "") == 0) return;
    TTF_Font *font = TTF_OpenFont("pixellocale-v-1-4.ttf", s);
    if (!font) {
        SDL_Log("Nem sikerult megnyitni a fontot! %s\n", TTF_GetError());
        exit(1);
    }

	///TTF megnyitása, inicializálása, keletkezõ szöveg adatainak kiszámolása
    SDL_Surface *szoveg;
    SDL_Texture *szoveg_texture;
    SDL_Rect hova = {0, 0, 0, 0};

    szoveg = TTF_RenderUTF8_Blended(font, text, (SDL_Color){r, g, b});
    szoveg_texture = SDL_CreateTextureFromSurface(getRen(), szoveg);

	Vector2 pos = Sz(2, '/',M(p1, '+', p2));

    hova.x = pos.x - szoveg->w / 2;
    hova.y = pos.y - szoveg->h / 2;
    hova.w = szoveg->w;
    hova.h = szoveg->h;

    SDL_RenderCopy(getRen(), szoveg_texture, NULL, &hova);
    SDL_FreeSurface(szoveg);
    SDL_DestroyTexture(szoveg_texture);

    TTF_CloseFont(font);

}

void schowScene(Elem *s) {
		if(s == NULL) return;
		int i = 0;
		while(s[i].type != ENDELEMENTS) {
			schowElem(s[i]);
			i++;
		}


}

void schowElem(Elem elem) {

	int width = 7;
	int thc = floor(width/sqrt(8));
	switch(elem.type) {
			case DIV:
				boxColor(getRen(), elem.a.x-width/2, elem.a.y-width/2, elem.b.x+width/2, elem.b.y+width/2, elem.backgroundColor == 0 ? c_bezs : elem.backgroundColor);
				thickLineColor(getRen(), elem.a.x, elem.a.y-width, elem.b.x, elem.a.y-width, width, c_vbarna);
				thickLineColor(getRen(), elem.b.x+width, elem.a.y, elem.b.x+width, elem.b.y, width, c_vbarna);
				thickLineColor(getRen(), elem.b.x-thc, elem.a.y-width, elem.b.x+width, elem.a.y+thc, width, c_vbarna);

				thickLineColor(getRen(), elem.b.x, elem.b.y+width, elem.a.x, elem.b.y+width, width, c_vbarna);
				thickLineColor(getRen(), elem.b.x-thc, elem.b.y+width, elem.b.x+width, elem.b.y-thc, width, c_vbarna);

				thickLineColor(getRen(), elem.a.x-width, elem.b.y, elem.a.x-width, elem.a.y, width, c_vbarna);
				thickLineColor(getRen(), elem.a.x+thc, elem.b.y+width, elem.a.x-width, elem.b.y-thc, width, c_vbarna);
				thickLineColor(getRen(), elem.a.x+thc, elem.a.y-width, elem.a.x-width, elem.a.y+thc, width, c_vbarna);

				if(abs(elem.b.x - elem.a.x) > 30 && abs(elem.a.y - elem.b.y) > 60 && elem.backgroundColor == 0) {
					SDL_Texture *kep = getKep("fagyi_div.png");
					if(kep == NULL) printf("hiba a kep betolteseben: %s", IMG_GetError());

					int width = abs(elem.b.x - elem.a.x);
					int height = abs(elem.b.y - elem.a.y);

					int a = width/(30+20);
					int b = height/(60+20);
					int mx = (width%50)/a;
					int my = (height%80)/b;

					int innenx = elem.a.x;
					int inneny = elem.a.y;



					SDL_Rect src = {0, 0, 30, 60};

					for(int i = 0; i < b; i++) {
						for(int j = 0; j < a; j++) {

							SDL_Rect dest = { j*50 + mx + innenx + 10, i*80 + my + inneny + 10, 30, 60};
							SDL_RenderCopy(getRen(), kep, &src, &dest);

						}
					}
				}
				break;
			case BUTTON:
				boxColor(getRen(), elem.a.x, elem.a.y, elem.b.x, elem.b.y, elem.backgroundColor);
				write(elem.schowText, 22, elem.a, elem.b, 0, 0, 0);
				break;
			case TXT:
				write(elem.schowText, elem.int_value, elem.a, elem.b, elem.backgroundColor / 0xffff, (elem.backgroundColor / 0x00ff) % 0xff, elem.backgroundColor % 0xffff);
				break;
			case IMG:
				{


				SDL_Texture *kep = getKep(elem.id);
				if(kep == NULL) perror("Nem sikerult megnyitni a kepet");
				SDL_Rect src = {0, 0, elem.b.x, elem.b.y};
				SDL_Rect dest = {elem.a.x, elem.a.y, elem.b.x, elem.b.y};
				SDL_RenderCopy(getRen(), kep, &src, &dest);
				}
				break;

			default: break;
	}
}


Elem *getElem(Elem *e, char *id) {
	if(e == NULL) return NULL;
	int i = 0;
	while(e[i].type != ENDELEMENTS) {
		if(strcmp(e[i].id, id) == 0) return &(e[i]);
		i++;
	}
	return NULL;
}

int *getInt(Elem *e, char *id) {
	if(e == NULL) return NULL;
	int i = 0;
	while(e[i].type != ENDELEMENTS) {
		if(strcmp(e[i].id, id) == 0) return &(e[i].int_value);
		i++;
	}
	return NULL;
}

bool *getBool(Elem *e, char *id) {
	int i = 0;
	while(e[i].type != ENDELEMENTS) {
		if(strcmp(e[i].id, id) == 0) return &(e[i].bool_value);
		i++;
	}
	return NULL;
}

bool clickBtn(SDL_Event event, Elem e, char *id) {
	if(strcmp(e.id, id) == 0 && e.type == BUTTON) {
		int x, y;
		SDL_GetMouseState(&x, &y);
		return (e.a.x < x && x < e.b.x ) && (e.a.y < y && y < e.b.y) && event.type == SDL_MOUSEBUTTONUP;
	}
	return false;
}

bool hoverBtn(Elem e, char *id) {
	if(strcmp(e.id, id) == 0) {
		int x, y;
		SDL_GetMouseState(&x, &y);
		return (e.a.x < x && x < e.b.x ) && (e.a.y < y && y < e.b.y);
	}
	return false;
}

bool isId(Elem elem, char *id) {
	return strcmp(elem.id, id) == 0;
}



