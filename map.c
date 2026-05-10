#include "map.h"

#include "functions.h"
#include <string.h>
#include <stdio.h>
#include <math.h>

#include "window.h"
#include "objects.h"
#include "entity.h"

#include "debugmalloc.h"
#include "scenes.h"

#include "images.h"


void loadMap(Palya *palya, char *lvl) {
	if(!palya->ini) {
		///map beolvasása
		strcpy(palya->lvl, lvl);

		char target[20] = "";
		strcat(target, "levels/");
		strcat(target, lvl);
		strcat(target, ".txt");
		strcpy(palya->lvl, lvl);
		FILE* fp;
		fp = fopen(target, "r");

		if(fp == NULL) {
			printf("Nem lehet megnyitni a fájlt %s", lvl);
			return;
		}

//		char parancsok[][50] = {"SIZE"};
		///fájl kiírása tömbökbe a könnyebb kezelhetőség miatt
		char line[256];
		char file[256][256];
		int k = 0;
		while(fgets(line, 256, fp) != NULL) strcpy(file[k++], line);
		fclose(fp);

		int i = 0;

		int n_player = 0;
		while(i < k) {
			if(file[i][0] != '%') {
				///alapadatok felvietele
				if(strstr(file[i], "SIZE") != NULL) {
					int meret;
					sscanf(file[i], "SIZE %d", &meret);
					palya->meret = meret+2;

					palya->layer1 = (Object**)malloc(palya->meret * sizeof(Object*));
					palya->layer2 = (Entity**)malloc(palya->meret * sizeof(Entity*));
					palya->layer3 = (Fruit**)malloc(palya->meret * sizeof(Fruit*));

					for(int i = 0; i < palya->meret; i++) {
						palya->layer1[i] = (Object*)malloc(palya->meret * sizeof(Object));
						palya->layer2[i] = (Entity*)malloc(palya->meret * sizeof(Entity));
						palya->layer3[i] = (Fruit*)malloc(palya->meret * sizeof(Fruit));
					}

					palya->ini = true;
					palya->multi = 0;
					for(int a = 0; a < palya->meret; a++) {
						for(int b = 0; b < palya->meret; b++) {
							if(a == 0 || b == 0 || a == palya->meret-1 || b == palya->meret-1)
								addObject(palya, (Object){.type = BLOKK, .pos = {a, b}});
							else
								addObject(palya, (Object){.type = GROUND, .pos = {a, b}});
							addEntity(palya, (Entity){.type = NOTHING, .pos = {a, b}});
//							addFruit(palya, (Fruit){.type = ROTTEN, .pos = {a, b}});
						}
					}

				}
				if(palya->ini) {
					if(strstr(file[i], "PLAYER")) {
						n_player++;
						if(n_player > getMulti()) {i++; continue;}
						if(n_player > 2) printf("\nhiba a jatekosok szamaban | line: %d\n", k);
						int x, y;
						sscanf(file[i], "PLAYER %d %d", &x, &y);
						if(palya->layer2[y][x].type == PLAYER) printf("\n Mar van ott egy player | line: %d\n", k);
						else addPlayer(palya, (Vector2){x, y}, n_player == 1 ? ARROW : WASD);
					}
					if(strstr(file[i], "SCORE")) {
						sscanf(file[i], "SCORE %d", &(palya->max_score));
					}
					if(strstr(file[i], "MAP")){
						i++;
						int m = 1;
						while(!strstr(file[i], "END")) {
							for(int l = 0; l < palya->meret; l++) {
								switch(file[i][l]) {
									case 'B': addObject(palya, (Object){.type = BLOKK, .pos = {l+1, m}}); break;
									case 'I': addEntity(palya, (Entity){.type = ICE, .pos = {l+1, m}}); break;
									case 'M': addObject(palya, (Object){.type = MELT, .pos = {l+1, m}}); break;

									case 'R': addObject(palya, (Object){.type = SLIDE, .pos = {l+1, m}, .irany = {1, 0}}); break;
									case 'L': addObject(palya, (Object){.type = SLIDE, .pos = {l+1, m}, .irany = {-1, 0}}); break;
									case 'U': addObject(palya, (Object){.type = SLIDE, .pos = {l+1, m}, .irany = {0, -1}}); break;
									case 'D': addObject(palya, (Object){.type = SLIDE, .pos = {l+1, m}, .irany = {0, 1}}); break;

									default: break;

								}
							}
							m++;
							i++;
						}
					}
					if(strstr(file[i], "ENEMY")) {
						i++;
						while(!strstr(file[i], "END")) {
							char tipus[8];
							int x, y;
							sscanf(file[i], "%s %d %d", tipus, &x, &y);
							if(strcmp(tipus, "E_GREEN") == 0) addEnemy(palya, (Vector2){x, y}, E_GREEN);
							if(strcmp(tipus, "E_YELLOW") == 0) addEnemy(palya, (Vector2){x, y}, E_YELLOW);
							if(strcmp(tipus, "E_BLUE") == 0) addEnemy(palya, (Vector2){x, y}, E_BLUE);
							i++;
						}
					}
					if(strstr(file[i], "FRUIT")) {
						int hullam;
						sscanf(file[i], "FRUIT %d", &hullam);
						palya->f_meret = hullam;
						palya->f_state = 0;
						palya->fruits = (fList**)malloc(hullam*sizeof(fList*)); //malloc ellenőrzése
						for(int l = 0; l < hullam; l++) palya->fruits[l] = NULL;
						i++;
						int almafa = 0;
						for(int l = 0; l < hullam; l++) {

							FruitType temp;
							if(strstr(file[i], "BANANA")) temp = BANANA;
							if(strstr(file[i], "GRAPE")) temp = GRAPE;
							if(strstr(file[i], "LEMON")) temp = LEMON;
							if(strstr(file[i], "ORANGE")) temp = ORANGE;

							i++;
							int k = 1;
							while(!strstr(file[i], "END")) {
								for(int m = 0; m < palya->meret-1; m++) {
									if(file[i][m] == 'X') {
										addfList(&(palya->fruits[l]), (Fruit){
															.type = temp,
															.pos = (Vector2){m+1, k},
															.elotte = (Vector2){-1, -1},
															.id = almafa++,
														});


									}
								}
								i++;
								k++;
							}
							i++;
						}

						loadFruit(palya);

					}
				} else {
					printf("\nNincs inicializálva a palya | line: %d\n", k);
				}
			}
			i++;
		}






	} else {
		printf("Inicializált palyat nem lehet modositani, fel kell szabaditani");
		return;
	}


}

void freePalya(Palya *palya){
	if(!palya->ini || palya == NULL) return;


	for(int i = 0; i < palya->meret; i++) {
		free(palya->layer1[i]);
		free(palya->layer2[i]);
		free(palya->layer3[i]);
	}
	free(palya->layer1);
	free(palya->layer2);
	free(palya->layer3);


	for(int i = 0; i < palya->f_meret; i++) {
		fList *mozgo = palya->fruits[i];
		while(mozgo != NULL) {
			fList *kov = mozgo->kov;
			free(mozgo);
			mozgo = kov;
		}

	}
	free(palya->fruits);

	palya->ini = false;
}

void generateMap(Palya *palya) {
	int el = WIDTH / palya->meret;
	int tol = WIDTH % palya->meret / 2;

	static int frutnak = 0;


			boxColor(getRen(), tol, tol, palya->meret*getEl(*palya)+tol, palya->meret*getEl(*palya)+tol, c_hatterkek);
SDL_Texture *kep;

				for(int i = 0; i < palya->meret; i++) {
					for(int j = 0; j < palya->meret; j++) {
						Object masolat1 = palya->layer1[i][j];
										if(masolat1.type == MELT || masolat1.type == SLIDE) {


					switch(palya->layer1[i][j].type) {
						case MELT: kep = getMeltImg(); break;
						case SLIDE: kep = getSlideImg(imux(masolat1.irany)-1); break;
						default: break;
					}


					SDL_Rect src = {1, 1, 54, 54};
					Vector2 p = {masolat1.pos.x * el + tol, masolat1.pos.y * el + tol-el + el};
					SDL_Rect dest = {p.x, p.y, el, el};
					SDL_RenderCopy(getRen(), kep, &src, &dest);
			}

//			if(palya->layer1[i][j].type == DEAD_PLAYER) printf("halott");

					}
				}
				schowDeadPlayers(*palya);

	for(int i = 0; i < palya->meret; i++) {
		for(int j = 0; j < palya->meret; j++) {
			//!objectek
			Object masolat1 = palya->layer1[i][j];


			if(masolat1.type == BLOKK)  {
					switch(palya->layer1[i][j].type) {
						case BLOKK: kep = getBlokkImg(); break;
						default: break;
					}
					SDL_Rect src = {0, 0, 56, 82};
					int magas = (int)(el*82/56);
					Vector2 p = {masolat1.pos.x * el + tol, masolat1.pos.y * el + tol-magas + el};
					SDL_Rect dest = {p.x, p.y, el, magas};
					SDL_RenderCopy(getRen(), kep, &src, &dest);
//
			}


			if(palya->layer3[i][j].type != ROTTEN) {
					kep = getFruitImg(palya->layer3[i][j].type-1);
				SDL_Rect src = {0, 0, 70, 70};
					Vector2 p = {masolat1.pos.x * el + tol, masolat1.pos.y * el + tol};
					SDL_Rect dest = {p.x, p.y - (getEl(*palya)/13)*sin(frutnak*6.28/460 + i*j*13), el, el };
					SDL_RenderCopy(getRen(), kep, &src, &dest);

//					filledCircleColor(getRen(), p.x, p.y, 5, 0xFF0000ff);
			}


				if(palya->layer2[i][j].type == ICE)  {

						switch(palya->layer2[i][j].type) {
							case ICE: kep = getIceImg(); break;
							default: break;
						}
						SDL_Rect src = {0, 0, 56, 82};
						int magas = (int)(el*82/56);
						Vector2 p = {palya->layer1[i][j].pos.x * el + tol, palya->layer1[i][j].pos.y * el + tol-magas + el };
						SDL_Rect dest = {p.x, p.y, el, magas};
						SDL_RenderCopy(getRen(), kep, &src, &dest);
				}
				if(palya->layer2[i][j].type == BREAK_ICE)  {

//										switch(palya.layer2[i][j].type) {
//											case ICE: kep = getIceImg(); break;
//											default: break;
//										}
										if(palya->layer2[i][j].kiloTime > 0) {
												int mertek = 10;
											int tolx = rand()%mertek-mertek/2;
											int toly = rand()%mertek-mertek/2;

											SDL_Rect src = {0, 0, 56, 82};
											int magas = (int)(el*82/56);
											Vector2 p = {palya->layer1[i][j].pos.x * el + tol + tolx, palya->layer1[i][j].pos.y * el + tol-magas + el + toly};
											SDL_Rect dest = {p.x, p.y, el, magas};
											SDL_RenderCopy(getRen(), getIceImg(), &src, &dest);
//										printf("%d\n", palya->layer2[i][j].kiloTime);

											palya->layer2[i][j].kiloTime -= 1;
										}
										if(palya->layer2[i][j].kiloTime == 0) {
											addEntity(palya, (Entity){.type = NOTHING, .pos = (Vector2){j, i}});
										}
				}







		}
		for(int j = 0; j < palya->meret; j++) {

			if(palya->layer2[i][j].type == PLAYER) {
//					printf("%d, ", i);

				schowPlayers(*palya, (Vector2){j, i}, 0);

			}
			if(palya->layer2[i][j].type >= E_GREEN) {
//				printf("%d\t", palya->layer2[i][j].id);
				schowEnemys(*palya, (Vector2){j, i});
			}
		}
	}



	frutnak += deltatime;





}

Object getObject(Palya palya, Vector2 pos) {
	return palya.layer1[pos.y][pos.x];
}

Entity getEntity(Palya palya, Vector2 pos) {
	return palya.layer2[pos.y][pos.x];
}
Entity *getEntityV(Palya *palya, Vector2 pos) {
	return &(palya->layer2[pos.y][pos.x]);
}

Vector2 getCoord(Palya palya, Vector2 pos_in_palya) {
	int el = getEl(palya);
	int tol = WIDTH % palya.meret / 2;
	return (Vector2) {pos_in_palya.x*el+tol+el/2, pos_in_palya.y*el+tol+el/2};
}

int getEl(Palya palya) {
	return WIDTH / palya.meret;
}
