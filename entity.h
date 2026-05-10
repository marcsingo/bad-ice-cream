#ifndef ENTITY_H_INCLUDED
#define ENTITY_H_INCLUDED

#include <SDL.h>
#include <SDL2_gfxPrimitives.h>
#include <stdbool.h>

#include "functions.h"
#include "map.h"

typedef struct dinEntity {
	Entity *tomb;
	int meret;
	bool ini;
} dinEntity;



typedef struct List {
	Entity elem;
	struct List *kov;
} List;




///-----------------------------------------------------------------------------------------------------

//!--- játékosok felszabadítása
void freePlayers();

//!--- hozzáad egy játékost a játékos listához, a lista csak a .c fájlban érhető el
void addPlayer(Palya *palya, Vector2 pos, IranyitasType iranytype);

//!--- Játékosok mozgásának feltételeit vizsgálja
void testPlayers(SDL_Event event, Palya palya);

//!--- Játékosok pozícióját mozgatja a feltételektõl függõen
void movePlayers(Palya *palya);

//!--- megjeleníti a játékosokat
void schowPlayers(Palya palya, Vector2 itt, int id);

//!--- igazat ad ha minden játékos isDead értéke igaz
bool isDiedAllPlayers();

//!--- specifikusan a halott játékosok megjelenítésével foglalkozik - törlés miatt
void schowDeadPlayers(Palya palya);

//!--- beállítja a játékosok értékeit győztesre
void setWin();

///-----------------------------------------------------------------------------------------------------

//!--- hozzáad egy ellenséget
void addEnemy(Palya *palya, Vector2 pos, EntityType type);

//!--- felszabadítja az ellenség listát
void freeEnemys();

//!--- megjeleníti az ellenségeket
void schowEnemys(Palya palya, Vector2 itt);

//!--- mozgatja az ellenségek pozícióját
void moveEnemys(Palya *palya);

///------------------------------------------------------------------------------------------------------

//!--- létrehoz egy jégfalat
void addIce(Palya *palya, Vector2 pos, Vector2 elotte, EntityType ilyet);

//!--- ha véget ér a jégfal, törölni kell
void removeIce(int id);

//!--- felszabadítja a jegek tömböt
void freeIces();

//!--- mozgatja a jegeket
void moveIces(Palya *palya);


///------------------------------------------------------------------------------------------------------

//!--- hozzáad egy entitást a páylához
void addEntity(Palya *p, Entity e);

#endif // ENTITY_H_INCLUDED
