#include <SDL.h>
#include <SDL2_gfxprimitives.h>
#include <stdbool.h>
#include <stdio.h>
#include "entity.h"
#include "map.h"
#include "window.h"
#include "objects.h"
#include "images.h"

#include <time.h>

#include "debugmalloc.h"

//! csak a fájlban eklérhetõ
static dinEntity players = {NULL, 0, false};

static dinEntity enemys = {NULL, 0, false};

static dinEntity ices = {NULL, 0, false};

List *almafa = NULL;

static int playerMoveTime = 10;

static IranyBool gombokA = {false, false, false, false};
static IranyBool gombokW = {false, false, false, false};

static bool enter = false;
static bool space = false;

static void addEntityDin(dinEntity *din, Entity e) {
	if(din->ini) {
		din->meret++;
		Entity *uj = (Entity*)malloc(din->meret * sizeof(Entity));
		for(int i = 0; i < din->meret-1; i++) uj[i] = din->tomb[i];
		uj[din->meret-1] = e;
		free(din->tomb);
		din->tomb = uj;
	} else {
		din->meret = 1;
		din->ini = true;
		din->tomb = (Entity*)malloc(din->meret*sizeof(Entity));
		din->tomb[0] = e;
	}
}

static void removeEntityDin(dinEntity *din, int id) {
	if(din->meret == 0) return;
	for(int i = 0; i < din->meret; i++) {
		if(din->tomb[i].id == id) {
			Entity *uj = (Entity*)malloc((din->meret-1)*sizeof(Entity));
			int k = 0;
			for(int j = 0; j < din->meret; j++) if(din->tomb[j].id != id) uj[k++] = din->tomb[j];
			din->meret--;
			free(din->tomb);
			din->tomb = uj;
			return;
		}
		return;
	}
}

///-------------------------------------------------------------------------------------------------------------------------------

void addPlayer(Palya *palya, Vector2 pos, IranyitasType iranytype) {
	static int almafa = 0;
	palya->layer2[pos.y][pos.x] = (Entity){.type = PLAYER, .pos = {pos.x, pos.y}};
	addEntityDin(&players, (Entity){
				.type = PLAYER,
				.pos = {pos.x, pos.y},
				.elotte = {pos.x, pos.y+1},
				.mozgas = {
					.type = iranytype,
					.moveTime = 0,
					.iranybool = {false, false, false, false, false},
					.irany = LE
					},
				.kiloTime = 0,
				.id = almafa++,
				.megj = {
					.type = IDLE_LE,
					.szam = 0,
					.itt = {17, 0},
					.meret = {20, 28},
					.m_time = 0,
				},
				.win = false,
				});
}

void freePlayers() {
	if(!players.ini) return;
	gombokA = (IranyBool){false, false, false, false};
	gombokW = (IranyBool){false, false, false, false};
	enter = false;
	space = false;
	free(players.tomb);
	players.ini = false;
	players.meret = 0;
}

static bool mehetPlayer(Palya palya, Vector2 pos) {
	int tON = 1;
	ObjectsType tilosO[] = {BLOKK};
	int tEN = 2;
	EntityType tilosE[] = {PLAYER, ICE};

	for(int i = 0; i < tON; i++) if(getObject(palya, pos).type == tilosO[i]) return false;
	for(int i = 0; i < tEN; i++) if(getEntity(palya, pos).type == tilosE[i]) return false;
	return true;
}

static bool mehetIce(Palya palya, Vector2 pos) {
	int tON = 1;
	ObjectsType tilosO[] = {BLOKK};
	int tEN = 2;
	EntityType tilosE[] = {PLAYER};

	for(int i = 0; i < tON; i++) if(getObject(palya, pos).type == tilosO[i]) return false;
	for(int i = 0; i < tEN; i++) if(getEntity(palya, pos).type == tilosE[i]) return false;
	return true;
}

void testPlayers(SDL_Event event, Palya palya) {

	switch(event.type) {
		case SDL_KEYDOWN:
			switch(event.key.keysym.sym) {
				case SDLK_RIGHT: gombokA.jobb = true; break;
				case SDLK_LEFT:  gombokA.bal  = true; break;
				case SDLK_UP:    gombokA.fel  = true; break;
				case SDLK_DOWN:  gombokA.le   = true; break;
				case SDLK_RETURN: enter       = true; break;

				case SDLK_d:     gombokW.jobb = true; break;
				case SDLK_a:     gombokW.bal  = true; break;
				case SDLK_w:     gombokW.fel  = true; break;
				case SDLK_s:     gombokW.le   = true; break;
				case SDLK_SPACE: space        = true; break;
			}
			break;
		case SDL_KEYUP:
			switch(event.key.keysym.sym) {
				case SDLK_RIGHT: gombokA.jobb = false; break;
				case SDLK_LEFT:  gombokA.bal  = false; break;
				case SDLK_UP:    gombokA.fel  = false; break;
				case SDLK_DOWN:  gombokA.le   = false; break;
				case SDLK_RETURN: enter       = false; break;

				case SDLK_d:     gombokW.jobb = false; break;
				case SDLK_a:     gombokW.bal  = false; break;
				case SDLK_w:     gombokW.fel  = false; break;
				case SDLK_s:     gombokW.le   = false; break;
				case SDLK_SPACE: space        = false; break;
			}
			break;
	}
}

static int getMSzam(MegjelenesType type) {
	if(type < 4) return 4;
	if(type < 8) return 8;
	if(type < 12) return 9;
	if(type == 12) return 8;
	if(type == 13) return 13;
	return 4;
}

void movePlayers(Palya *palya) {


/// játékosok animációjáért felelős rész
	for(int i = 0; i < players.meret; i++) {

		if(players.tomb[i].megj.m_time > 60) {
			players.tomb[i].megj.szam++;
			players.tomb[i].megj.m_time = 0;
		}
		if(players.tomb[i].megj.type == DEAD && players.tomb[i].megj.szam >= 12) players.tomb[i].megj.szam = 12;
		if(players.tomb[i].megj.type == WIN && players.tomb[i].megj.szam >= getMSzam(players.tomb[i].megj.type)) {
			players.tomb[i].megj.szam = 0;
		}
		players.tomb[i].megj.m_time += deltatime;

		///halálukért felel
		if(players.tomb[i].win || players.tomb[i].isDied)  {
				continue;
		}
		if((getEntity(*palya, players.tomb[i].pos).type != ICE && getEntity(*palya, players.tomb[i].pos).type != PLAYER) || players.tomb[i].isDied) {
			players.tomb[i].isDied = true;
			players.tomb[i].megj.type = DEAD;

			continue;
		}

		/// gyümölcsszedés
		if(getFruit(*palya, players.tomb[i].pos).type != ROTTEN) {
			palya->fruits[palya->f_state] = removefList(palya->fruits[palya->f_state], getFruit(*palya, players.tomb[i].pos).id);
			addFruit(palya, (Fruit){.type = ROTTEN, .pos = players.tomb[i].pos});
		}

		///mozgáshoz szükséges állapotok felírása
	if(players.tomb[i].megj.type < 8) {
		if(players.tomb[i].mozgas.type == ARROW && !players.tomb[i].mozgas.iranybool.mozog) {
			if(gombokA.jobb) players.tomb[i].mozgas.iranybool = (IranyBool){true, false, false, false};
			if(gombokA.bal ) players.tomb[i].mozgas.iranybool = (IranyBool){false, true, false, false};
			if(gombokA.fel ) players.tomb[i].mozgas.iranybool = (IranyBool){false, false, true, false};
			if(gombokA.le  ) players.tomb[i].mozgas.iranybool = (IranyBool){false, false, false, true};
			if(players.tomb[i].kiloTime == 0 && enter && mehetIce(*palya, players.tomb[i].elotte)) { players.tomb[i].kiloTime = 20;}
			if(!(gombokA.jobb || gombokA.bal || gombokA.fel || gombokA.le)) players.tomb[i].mozgas.iranybool = (IranyBool){false, false, false, false};
		}
		if(players.tomb[i].mozgas.type == WASD && !players.tomb[i].mozgas.iranybool.mozog) {
			if(gombokW.jobb) players.tomb[i].mozgas.iranybool = (IranyBool){true, false, false, false};
			if(gombokW.bal ) players.tomb[i].mozgas.iranybool = (IranyBool){false, true, false, false};
			if(gombokW.fel ) players.tomb[i].mozgas.iranybool = (IranyBool){false, false, true, false};
			if(gombokW.le  ) players.tomb[i].mozgas.iranybool = (IranyBool){false, false, false, true};
			if(players.tomb[i].kiloTime == 0 && space && mehetIce(*palya, players.tomb[i].elotte)) {players.tomb[i].kiloTime = 20;}
			if(!(gombokW.jobb || gombokW.bal || gombokW.fel || gombokW.le)) players.tomb[i].mozgas.iranybool = (IranyBool){false, false, false, false};
		}
	}



//		if(7 < players.tomb[i].megj.type && players.tomb[i].megj.type < 12) printf("%d\n\n", players.tomb[i].megj.szam);

		if(players.tomb[i].kiloTime > 0) players.tomb[i].kiloTime--;

		IranyBool q = players.tomb[i].mozgas.iranybool;
		Irany elozo = players.tomb[i].mozgas.irany;

		if(q.fel)  players.tomb[i].mozgas.irany = FEL;
		else if(q.le)   players.tomb[i].mozgas.irany = LE;
		else if(q.jobb) players.tomb[i].mozgas.irany = JOBBRA;
		else if(q.bal)  players.tomb[i].mozgas.irany = BALRA;



		players.tomb[i].mozgas.iranybool.mozog = (q.bal || q.fel || q.jobb || q.le) && !enter;

		///jtákos állapotának felírása a megjelenítéshez
		if(players.tomb[i].megj.type != DEAD && players.tomb[i].megj.type != WIN) {
			if(players.tomb[i].mozgas.type == ARROW){
				if(enter || (7 < players.tomb[i].megj.type && players.tomb[i].megj.type <= 12)) {
					if(getEntity(*palya, players.tomb[i].elotte).type == NOTHING) {
						players.tomb[i].megj.type = players.tomb[i].mozgas.irany+8;
						players.tomb[i].mozgas.iranybool.mozog = false;
					} else if(getEntity(*palya, players.tomb[i].elotte).type == ICE) {
						players.tomb[i].megj.type = 12;

					}
				} else {
					if(!players.tomb[i].mozgas.iranybool.mozog) {
						if((int)players.tomb[i].megj.type != (int)players.tomb[i].mozgas.irany) players.tomb[i].megj.szam = 0;
						players.tomb[i].megj.type = players.tomb[i].mozgas.irany;
					} else {
						if(players.tomb[i].megj.type != players.tomb[i].mozgas.irany+4) players.tomb[i].megj.szam = 0;
						players.tomb[i].megj.type = players.tomb[i].mozgas.irany+4;
					}


				}
			}
			if(players.tomb[i].mozgas.type == WASD){
				if(space || (7 < players.tomb[i].megj.type && players.tomb[i].megj.type <= 12)) {
					if(getEntity(*palya, players.tomb[i].elotte).type == NOTHING) {
						players.tomb[i].megj.type = players.tomb[i].mozgas.irany+8;
					} else if(getEntity(*palya, players.tomb[i].elotte).type == ICE) {
						players.tomb[i].megj.type = 12;

					}
				} else {
					if(!players.tomb[i].mozgas.iranybool.mozog) {
						if((int)players.tomb[i].megj.type != (int)players.tomb[i].mozgas.irany) players.tomb[i].megj.szam = 0;
						players.tomb[i].megj.type = players.tomb[i].mozgas.irany;
					} else {
						if(players.tomb[i].megj.type != players.tomb[i].mozgas.irany+4) players.tomb[i].megj.szam = 0;
						players.tomb[i].megj.type = players.tomb[i].mozgas.irany+4;
					}


				}
			}
		}



		///az állapottól függő függvények: jégfúvás
		if(players.tomb[i].megj.szam == getMSzam(players.tomb[i].megj.type)) {

			if((7 < players.tomb[i].megj.type && players.tomb[i].megj.type < 12)) {
				addIce(palya, players.tomb[i].elotte, M(players.tomb[i].elotte, '+' ,M(players.tomb[i].elotte, '-', players.tomb[i].pos)), ICE);

				players.tomb[i].megj.type -= 8;
			}
			if(players.tomb[i].megj.type == BREAK) {
				addIce(palya, players.tomb[i].elotte, M(players.tomb[i].elotte, '+' ,M(players.tomb[i].elotte, '-', players.tomb[i].pos)), ICE);

				players.tomb[i].megj.type = IDLE_LE;
			}

		}

		if(players.tomb[i].megj.szam >= getMSzam(players.tomb[i].megj.type)) players.tomb[i].megj.szam = 0;




		///irany egységének meghatározása
		switch(players.tomb[i].mozgas.irany) {
			case JOBBRA: players.tomb[i].elotte = (Vector2){players.tomb[i].pos.x + 1, players.tomb[i].pos.y}; break;
			case BALRA:  players.tomb[i].elotte = (Vector2){players.tomb[i].pos.x - 1, players.tomb[i].pos.y}; break;
			case FEL:    players.tomb[i].elotte = (Vector2){players.tomb[i].pos.x, players.tomb[i].pos.y - 1}; break;
			case LE:     players.tomb[i].elotte = (Vector2){players.tomb[i].pos.x, players.tomb[i].pos.y + 1}; break;
		}
//		printf("%s\n", elozo == players.tomb[i].mozgas.irany ? "egyezik" : "nem");
		if(elozo == players.tomb[i].mozgas.irany) {
	//	printf("%s\n", players.tomb[i].mozgas.mozog ? "mozog" : "all");
			if( (players.tomb[i].mozgas.iranybool.mozog)&& players.tomb[i].mozgas.moveTime == 0) {

					if(mehetPlayer(*palya, players.tomb[i].elotte) ) {

						players.tomb[i].mozgas.moveTime = playerMoveTime;

						///játékos léptetése
						Vector2 e = M(players.tomb[i].elotte, '-', players.tomb[i].pos); /// játékos iránya
						addEntity(palya, (Entity){.type = NOTHING, .pos = players.tomb[i].pos}); /// játékos kitörlése a térképről
						players.tomb[i].pos = M(players.tomb[i].pos, '+', e); /// játékos pozíciójának változtatása
						players.tomb[i].elotte = M(players.tomb[i].elotte, '+', e); /// irányának pozíciójának változtatása
						addEntity(palya, (Entity){.type = PLAYER, .pos = players.tomb[i].pos}); /// új játékos hozzáadása a térképhez
		//				players.tomb[i].mozgas.moveTime -= time;

					} else {
						players.tomb[i].mozgas.iranybool.mozog = false;
					}
				}
			}

//			printf("%d, ", players.tomb[i].megj.m_time);
	}
//	printf("\n");
}
bool isDiedAllPlayers() {
	for(int i = 0; i < players.meret; i++) {
		if(!players.tomb[i].isDied) return false;
	}
	return true;
}

void schowDeadPlayers(Palya palya) {
	for(int i = 0; i < players.meret; i++) {
		if(players.tomb[i].isDied) {
//				printf("%d, ", players.tomb[i].id);
			schowPlayers(palya, (Vector2){-1, -1}, 1);
		}
	}
}


/// egyes képek pixelpozíciójának megadása
static SDL_Rect getKepKoordPlayer(MegjelenesType type) {
	SDL_Rect temp;
	switch(type) {
		case IDLE_FEL:    temp = (SDL_Rect){17, 0, 20, 28}; break;
		case IDLE_JOBBRA: temp = (SDL_Rect){106, 30, 19, 28}; break;
		case IDLE_LE:     temp = (SDL_Rect){106, 0, 20, 28}; break;
		case IDLE_BALRA:  temp = (SDL_Rect){0, 30, 19, 28}; break;

		case MOVE_BALRA:  temp = (SDL_Rect){0, 156, 19, 30}; break;
		case MOVE_JOBBRA:  temp = (SDL_Rect){0, 124, 19, 30}; break;
		case MOVE_FEL:  temp = (SDL_Rect){0, 92, 20, 30}; break;
		case MOVE_LE:  temp = (SDL_Rect){0, 60, 20, 30}; break;

		case ICEING_FEL: temp = (SDL_Rect){0, 231, 28, 40}; break;
		case ICEING_LE: temp = (SDL_Rect){0, 189, 30, 40}; break;
		case ICEING_BALRA: temp = (SDL_Rect){0, 315, 33, 40}; break;
		case ICEING_JOBBRA: temp = (SDL_Rect){0, 273, 33, 40}; break;

		case BREAK: temp = (SDL_Rect){0, 358, 23, 29}; break;

		case DEAD: temp = (SDL_Rect){0, 389, 26, 33}; break;
		case WIN: temp = (SDL_Rect){0, 425, 23, 36}; break;

		default: temp = (SDL_Rect){17, 0, 20, 28}; break;
	}
	return temp;
}



void schowPlayers(Palya palya, Vector2 itt, int id) {
	for(int i = 0; i < players.meret; i++) {

			if(!E(players.tomb[i].pos, itt) && id != 1) continue;

//			if(players.tomb[i].megj.type == DEAD) printf("alma");

		SDL_Rect src = getKepKoordPlayer(players.tomb[i].megj.type);
		src.x += i*365;
//		printf("%d\n", i);
		double tol = getEl(palya)/20;
//		printf("%d, ", getEl(palya));

		Vector2 balf = {tol*src.w/2, tol*src.h-getEl(palya)/2};

		Vector2 sC = M(getCoord(palya, players.tomb[i].pos), '-', balf);
		if(players.tomb[i].mozgas.moveTime > 0) {
			players.tomb[i].mozgas.moveTime--;
			///csúszás animáció koordinátáinak kiszámítása
			sC = M(M(( Sz(-1*players.tomb[i].mozgas.moveTime, '*', Sz(playerMoveTime, '/', M(getCoord(palya, players.tomb[i].elotte), '-', getCoord(palya, players.tomb[i].pos))))  ), '+', getCoord(palya, players.tomb[i].pos)), '-', balf);
			if(players.tomb[i].mozgas.moveTime <= 0) players.tomb[i].mozgas.iranybool.mozog = false;
		}
		src.x += src.w*players.tomb[i].megj.szam + 2*players.tomb[i].megj.szam;

//		if(players.tomb[i].megj.type == DEAD) printf("alma");


		SDL_Rect dest = {sC.x, sC.y, tol*src.w, tol*src.h};
//		boxColor(getRen(), sC.x, sC.y, sC.x + dest.w, sC.y + dest.h, 0x00000030);
		SDL_RenderCopy(getRen(), getPlayersImg(), &src, &dest);
//		circleColor(getRen(), getCoord(palya, players.tomb[i].elotte).x, getCoord(palya, players.tomb[i].elotte).y, getEl(palya)/2*0.2, 0x00FF00FF);

	}
}

void setWin()
 {
 	for(int i = 0; i < players.meret; i++) {
		players.tomb[i].megj.type = WIN;
		players.tomb[i].win = true;
 	}
 }
///-------------------------------------------------------------------------------------------------------------------------------------
///hasonló nomenklatúra mint a playernél, hasonló dolgot csibnálnak a függvények, alakilak
static SDL_Rect getKepKoordEnemy(MegjelenesType type) {
	SDL_Rect temp;
	if(type <= E_GREEN_BALRA) {
		switch(type) {
			case E_GREEN_FEL: temp = (SDL_Rect){1, 55, 31, 24}; break;
			case E_GREEN_LE: temp = (SDL_Rect){1, 81, 30, 24}; break;
			case E_GREEN_JOBBRA: temp = (SDL_Rect){1, 1, 21, 25}; break;
			case E_GREEN_BALRA: temp = (SDL_Rect){1, 28, 21, 25}; break;
			default: break;
		}
	} else
	if(type <= E_BLUE_BALRA) {
		switch(type) {
			case E_BLUE_FEL: temp = (SDL_Rect){1, 81, 21, 37}; break;
			case E_BLUE_LE: temp = (SDL_Rect){1, 120, 21, 37}; break;
			case E_BLUE_JOBBRA: temp = (SDL_Rect){1, 1, 18, 38}; break;
			case E_BLUE_BALRA: temp = (SDL_Rect){1, 41, 18, 38}; break;
			default: break;
		}

	} else
	if(type <= E_YELLOW_BALRA) {
		switch(type) {
			case E_YELLOW_FEL: temp = (SDL_Rect){1, 69, 19, 34}; break;
			case E_YELLOW_LE: temp = (SDL_Rect){1, 105, 19, 34}; break;
			case E_YELLOW_JOBBRA: temp = (SDL_Rect){1, 1, 19, 32}; break;
			case E_YELLOW_BALRA: temp = (SDL_Rect){1, 35, 19, 32}; break;
			default: break;
		}

	} else
	if(type >= E_GREEN_NOTMOVE) {
		switch(type) {

		case E_GREEN_NOTMOVE: temp = (SDL_Rect){1, 107, 17, 34}; break;
		case E_BLUE_NOTMOVE: temp = (SDL_Rect){1, 159, 18, 49}; break;
		case E_YELLOW_NOTMOVE: temp = (SDL_Rect){1, 141, 17, 45}; break;
		default: break;
		}
	}
	return temp;
}
static int lenEntity = 0;
void addEnemy(Palya *palya, Vector2 pos, EntityType type) {
	palya->layer2[pos.y][pos.x] = (Entity){.type = type, .pos = pos, .id = lenEntity};
	Vector2 elotte;

	int r = rand() % 4 +1;

	elotte = M(pos, '+', emux(r));

//				printf("%d", almafa);
	addEntityDin(&enemys, (Entity){
				.type = type,
				.pos = pos,
				.elotte = elotte,
				.mozgas = {
					.type = OWN,
					.moveTime = 0,
					.iranybool = {false, false, false, false, false},
					.irany = LE
					},
				.id = lenEntity++,
				.megj = {
					.type = (type-6)*4+14,
					.szam = 0,
					.m_time = 0,
				}
				});

}

void freeEnemys() {
	if(!enemys.ini) return;
	lenEntity = 0;
	free(enemys.tomb);
	enemys.ini = false;
	enemys.meret = 0;
}

static int getEnemyTime(EntityType type) {
	int enemyMoveTime;
		switch(type) {
			case E_GREEN: enemyMoveTime = 20; break;
			case E_YELLOW: enemyMoveTime = 20; break;
			case E_BLUE: enemyMoveTime = 16; break;
			default: enemyMoveTime = 14;
		}
		return enemyMoveTime;
}

static int getMSzamEnemy(MegjelenesType type) {
	if(type <= E_YELLOW_BALRA) return 8;
	if(type  == E_YELLOW_NOTMOVE) return 4;
	return 6;
}


void schowEnemys(Palya palya, Vector2 itt) {
	for(int i = 0; i < enemys.meret; i++) {

		if(!E(enemys.tomb[i].pos, itt)) continue;
		SDL_Rect src = getKepKoordEnemy(enemys.tomb[i].megj.type);
//		printf("%d\n", i);
		double tol = getEl(palya)/20;
//		printf("%d, ", getEl(palya));

		src.x += (enemys.tomb[i].type-E_GREEN)*276;
//		if(src.x > 276 && enemys.tomb[i].type == E_BLUE) //src = (SDL_Rect){277, 1, 18, 38};
//			printf("%d", src.x);

		Vector2 balf = {tol*src.w/2, tol*src.h-getEl(palya)/2};

		Vector2 sC = M(getCoord(palya, enemys.tomb[i].pos), '-', balf);


		int enemyMoveTime = getEnemyTime(enemys.tomb[i].type);


		if((enemys.tomb[i].mozgas.moveTime > 0 ) && enemys.tomb[i].mozgas.moveTime != 0) {
			sC = M( M( Sz(-1*enemys.tomb[i].mozgas.moveTime, '*', Sz(enemyMoveTime, '/', M(getCoord(palya, enemys.tomb[i].elotte), '-', getCoord(palya, enemys.tomb[i].pos)))  )    , '+', getCoord(palya, enemys.tomb[i].pos)), '-', balf);
		}

		src.x += src.w*enemys.tomb[i].megj.szam + 2*enemys.tomb[i].megj.szam;

		SDL_Rect dest = {sC.x, sC.y, tol*src.w, tol*src.h};
		SDL_RenderCopy(getRen(), getGreenImg(), &src, &dest);
	enemys.tomb[i].megj.m_time += deltatime;
	}
}

static bool mehetEnemy(Palya palya, Vector2 pos) {
	int tON = 1;
	ObjectsType tilosO[] = {BLOKK};
	int tEN = 4;
	EntityType tilosE[] = {E_BLUE, E_GREEN, E_YELLOW, ICE};

	for(int i = 0; i < tON; i++) if(getObject(palya, pos).type == tilosO[i]) return false;
	for(int i = 0; i < tEN; i++) if(getEntity(palya, pos).type == tilosE[i]) return false;
	return true;
}


static Vector2 kitolt(int ***tav, Palya palya, int d) {
//	if((*tav)[y][x] != 0)
//		return;

///átírni nem rekurzívra:
///amíg van nulla: külön függvény
///átnézzük az elemeket -> minden szám mellé eggyal nála nagyobbat kell írni


	bool kilep = false;
	bool nul = true;
	while(!kilep && nul) {
		kilep = false;
		bool temp = false;

		///megvizsgálja a mellette levő szomsédos elemeket és beírja a tőle vett távolságot
		for(int i = 0; i < palya.meret; i++) {
			for(int j = 0; j < palya.meret; j++) {

				if((*tav)[i][j] == d) {


					if((*tav)[i][j+1] == 0 || (*tav)[i][j+1] == d+1) {(*tav)[i][j+1] = d+1;  temp = true;}
					if((*tav)[i-1][j] == 0 || (*tav)[i-1][j] == d+1) {(*tav)[i-1][j] = d+1;  temp = true;}
					if((*tav)[i][j-1] == 0 || (*tav)[i][j-1] == d+1) {(*tav)[i][j-1] = d+1;  temp = true;}
					if((*tav)[i+1][j] == 0 || (*tav)[i+1][j] == d+1) {(*tav)[i+1][j] = d+1;  temp = true;}


					if(getEntity(palya, (Vector2){j, i}).type == PLAYER) {return (Vector2){j, i};}
				}
				if(!nul) break;


			}
			if(!nul) break;
		}
					nul = nul && temp;
		d++;
	}

	if(!kilep) {(*tav)[0][0] = -1;}


	return (Vector2){-1, -1};
}

static Vector2 enemyKerget(Palya palya, int k) {
	int **masol = (int**)malloc(palya.meret*sizeof(int*));
	for(int i = 0; i < palya.meret; i++) masol[i] = (int*)malloc(palya.meret*sizeof(int));

	for(int i = 0; i < palya.meret; i++) for(int j = 0; j < palya.meret; j++) masol[i][j] = 0;
	for(int i = 0; i < palya.meret; i++) for(int j = 0; j < palya.meret; j++) if(!mehetEnemy(palya, (Vector2){i, j})) masol[j][i] = palya.meret*palya.meret+100;

	masol[enemys.tomb[k].pos.y][enemys.tomb[k].pos.x] = 1;


	Vector2 jel = kitolt(&masol, palya, 1);

	///visszafejti a pozíciót
	if(masol[0][0] != -1) {
		while(masol[jel.y][jel.x] > 2) {
			if(masol[jel.y][jel.x + 1] < masol[jel.y][jel.x] && masol[jel.y][jel.x + 1] != 0) {Ertek(&jel, (Vector2){jel.x+1, jel.y}); continue;}
			else if(masol[jel.y][jel.x - 1] < masol[jel.y][jel.x] && masol[jel.y][jel.x - 1] != 0) {Ertek(&jel, (Vector2){jel.x-1, jel.y}); continue;}
			else if(masol[jel.y - 1][jel.x] < masol[jel.y][jel.x] && masol[jel.y - 1][jel.x] != 0) {Ertek(&jel, (Vector2){jel.x, jel.y-1}); continue;}
			else if(masol[jel.y + 1][jel.x] < masol[jel.y][jel.x] && masol[jel.y + 1][jel.x] != 0) {Ertek(&jel, (Vector2){jel.x, jel.y+1}); continue;}
		}
	} else {
		jel = enemys.tomb[k].elotte;
	}


	for(int i = 0; i < palya.meret; i++) free(masol[i]);
	free(masol);

	return jel;

}

void moveEnemys(Palya *palya) {
	for(int i = 0; i < enemys.meret; i++) {

		int enemyMoveTime = getEnemyTime(enemys.tomb[i].type);

		if(enemys.tomb[i].mozgas.moveTime == 0) {
			Vector2 e = M(enemys.tomb[i].elotte, '-', enemys.tomb[i].pos);

			Vector2 tempelotte = enemys.tomb[i].elotte;
			if(enemys.tomb[i].type == E_BLUE && rand()%20 < 7 ) {
				e = emux(rand()%4 + 1);
				tempelotte = M(enemys.tomb[i].pos, '+', e);
			}

			if(mehetEnemy(*palya, tempelotte)) {
				if(enemys.tomb[i].type == E_YELLOW) {
					Vector2 pelda = enemyKerget(*palya, i);
						e = M(pelda, '-', enemys.tomb[i].pos);
				}

				enemys.tomb[i].megj.type = imux(e)+E_GREEN_FEL-1 + (enemys.tomb[i].type-E_GREEN)*4;



				enemys.tomb[i].mozgas.moveTime = enemyMoveTime;

				addEntity(palya, (Entity){.type = NOTHING, .pos = enemys.tomb[i].pos});

//				if(getEntity(*palya, enemys.tomb[i].pos).type == PLAYER) printf("PLAYER");

					enemys.tomb[i].pos = M(enemys.tomb[i].pos, '+', e);
					enemys.tomb[i].elotte = M(enemys.tomb[i].pos, '+', e);


				addEntity(palya, (Entity){.type = enemys.tomb[i].type, .pos = enemys.tomb[i].pos});
			} else {
				int darab = 0;
				///addig forgatjuk amíg nem talál irányt, kilépési feltétellel, ne legyen végtelenciklus
				do {
					darab++;

					int temp = e.x;
					e.x = e.y * -1;
					e.y = temp;

					enemys.tomb[i].elotte = (Vector2)M(enemys.tomb[i].pos, '+', e);
				} while(!mehetEnemy(*palya, enemys.tomb[i].elotte) && darab <= 4);
				if(darab == 5) enemys.tomb[i].megj.type = E_GREEN_NOTMOVE + enemys.tomb[i].type-E_GREEN;

			}
		} else {
			enemys.tomb[i].mozgas.moveTime--;
		}
				if(enemys.tomb[i].megj.m_time > 60) {
			enemys.tomb[i].megj.szam++;
			enemys.tomb[i].megj.m_time = 0;
		}
		if(enemys.tomb[i].megj.szam >= getMSzamEnemy(enemys.tomb[i].megj.type)) enemys.tomb[i].megj.szam = 0;


	}
}

///-----------------------------------------------------------------------------------------------------------------------------

/**<
jegek működéséről:
A tömbben mindig a futó jégfel adatait tároljuk el (vezérjég) és ha már nem tud több jeget lerakni, meghal */

void addIce(Palya *palya, Vector2 pos, Vector2 elotte, EntityType ilyet) {
	static int almafa = 0;
	if(mehetIce(*palya, pos)) {
		if(ilyet == DELETE_ICE) {
			addEntityDin(&ices, (Entity){
							.type = DELETE_ICE,
							.pos = pos,
							.mozgas = {
								.type = OWN,
								.moveTime = 40,
							},
							.id = almafa++,
						});
						return;
		}
		palya->layer2[pos.y][pos.x] = (Entity){.type = getEntity(*palya, pos).type == NOTHING ? ICE : NOTHING, .pos = pos};
		addEntityDin(&ices, (Entity){
						.type = getEntity(*palya, pos).type == NOTHING ? ICE : NOTHING,
						.pos = pos,
						.elotte = elotte,
						.mozgas = {
							.type = OWN,
							.moveTime = 3,
							.iranybool = {false, false, false, false, false},
						},
						.id = almafa++,
					});
		if(getObject(*palya, pos).type == MELT) addIce(palya, pos, pos, DELETE_ICE);

	}
}

void freeIces() {
	if(!ices.ini) return;
	free(ices.tomb);
	ices.ini = false;
	ices.meret = 0;
}

void moveIces(Palya *palya) {
	for(int i = 0; i < ices.meret; i++) {

		if(ices.tomb[i].type == DELETE_ICE) {
			if(ices.tomb[i].mozgas.moveTime == 0) {
				addEntity(palya, (Entity){.type = BREAK_ICE, .pos = ices.tomb[i].pos, .kiloTime = 10});
				removeEntityDin(&ices, ices.tomb[i].id);
			} else {
				ices.tomb[i].mozgas.moveTime--;
			}
			continue;
		}

		if(ices.tomb[i].mozgas.moveTime == 0) {
			ices.tomb[i].mozgas.moveTime = 2;

			if(getObject(*palya, ices.tomb[i].pos).type == SLIDE) {

				Object temp = getObject(*palya, ices.tomb[i].pos);
				Ertek(&(ices.tomb[i].elotte), M(ices.tomb[i].pos, '+', temp.irany));

			}

			if(!mehetIce(*palya, ices.tomb[i].elotte) || getEntity(*palya, ices.tomb[i].elotte).type != ices.tomb[i].type) {removeEntityDin(&ices, ices.tomb[i].id); break;}


			Vector2 e = M(ices.tomb[i].elotte, '-', ices.tomb[i].pos);
			ices.tomb[i].pos = M(ices.tomb[i].pos, '+', e);
			ices.tomb[i].elotte = M(ices.tomb[i].elotte, '+', e);

			addEntity(palya, (Entity){.type = getEntity(*palya, ices.tomb[i].pos).type == NOTHING ? ICE : BREAK_ICE, .pos = ices.tomb[i].pos, .kiloTime = 10});

			if(getObject(*palya, ices.tomb[i].pos).type == MELT) {
						addIce(palya, ices.tomb[i].pos, ices.tomb[i].pos, DELETE_ICE);
			}

		} else {
			ices.tomb[i].mozgas.moveTime--;
		}

	}

}

void addEntity(Palya *p, Entity e) {
	p->layer2[e.pos.y][e.pos.x] = e;
}
