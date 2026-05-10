#ifndef MAP_H_INCLUDED
#define MAP_H_INCLUDED

#include <stdlib.h>
#include <stdbool.h>

#include "functions.h"

//entity.h
//!********************************************************************
//!---------------------------Entityhez--------------------------------
//!********************************************************************


//! Szükséges enumok a játékohoz

typedef enum EntityType {
	/**---ÁLTALÁNOS---**/ NOTHING,
	/**----JÁTÉKOS----**/ PLAYER, DEAD_PLAYER, BREAK_ICE, ICE, BORN_ICE, DELETE_ICE,
	/**---ELENSÉGEK---**/ E_GREEN, E_BLUE, E_YELLOW
} EntityType;

typedef enum IranyitasType {
	/**----WASDvel----**/ WASD,
	/**---nyilakkal---**/ ARROW,
	/**----egyéni-----**/ OWN
} IranyitasType;

typedef enum Irany {FEL, JOBBRA,  LE, BALRA} Irany;

typedef enum MegjelenesType {
	IDLE_FEL, IDLE_JOBBRA, IDLE_LE, IDLE_BALRA,
	MOVE_FEL, MOVE_JOBBRA, MOVE_LE, MOVE_BALRA,
	ICEING_FEL, ICEING_JOBBRA, ICEING_LE, ICEING_BALRA,
	BREAK, DEAD, WIN,

	E_GREEN_FEL, E_GREEN_JOBBRA, E_GREEN_LE, E_GREEN_BALRA,
	E_BLUE_FEL, E_BLUE_JOBBRA, E_BLUE_LE, E_BLUE_BALRA,
	E_YELLOW_FEL, E_YELLOW_JOBBRA, E_YELLOW_LE, E_YELLOW_BALRA,
	E_GREEN_NOTMOVE, E_BLUE_NOTMOVE, E_YELLOW_NOTMOVE
 } MegjelenesType;

//! Egy entitás leírása
//! ide tartozik a plyaer, ellenség8

typedef struct IranyBool {
	bool jobb, bal, fel, le;
	bool mozog;
} IranyBool;

typedef struct Mozgas {
	IranyitasType type;
	int moveTime;
	IranyBool iranybool;
	Irany irany;
} Mozgas;

typedef struct Megjelenes {
	MegjelenesType type;
	Vector2 itt; //képen hova mutat az ő képei
	Vector2 meret; //képen hova mutat az ő képei
	int szam;
	int m_time;
}Megjelenes;

typedef struct Entity {
	EntityType type;
	Vector2 pos;
	Vector2 elotte;
	Mozgas mozgas;
	Megjelenes megj;
	int kiloTime;
	int id;
	bool isDied;
	bool win;
} Entity;



//objects.h
//!********************************************************************
//!---------------------------Objecthez--------------------------------
//!********************************************************************

typedef enum ObjectType {
	GROUND, BLOKK, MELT, SLIDE
} ObjectsType;

typedef struct Object {
	ObjectsType type;
	Vector2 pos;
	Vector2 irany;
} Object;


//objects.h
//!********************************************************************
//!--------------------------Gyümölcshöz-------------------------------
//!********************************************************************

typedef enum FruitType {
	ROTTEN,
	BANANA, GRAPE, LEMON, ORANGE
} FruitType;

typedef struct Fruit {
	FruitType type;
	Vector2 pos;
	Vector2 elotte;
	int id;
} Fruit;

typedef struct fList {
	Fruit elem;
	struct fList *kov;
} fList;



//!********************************************************************
//!---------------------------Palyahoz---------------------------------
//!********************************************************************


typedef struct Palya{
	Object **layer1;
	Entity **layer2;
	int meret;
	bool ini;
	char lvl[5];

	int multi;


	Fruit **layer3;

	int f_meret;
	int f_state; //f_state <= f_meret
	fList **fruits;

	int max_score;

} Palya;


//!--- inicializálja a palyat
//!--- betölti a megfelelő txt fájlt és átformázza
void loadMap(Palya *palya, char *lvl);

//!--- felszabadítja a pályát és falsra állítja az ini-t
void freePalya(Palya *palya);

//!--- megjeleníti a pálya aktuális állását ha inicializálva van
void generateMap(Palya *palya);


//!--- lekéri az elsõ szinten levõ objektumot
Object getObject(Palya p, Vector2 pos);

//!--- lekéri a második szinten levõ entityt
Entity getEntity(Palya p, Vector2 pos);

//!--- lekér egy Entityt pozíció alapján
Entity *getEntityV(Palya *p, Vector2 pos);

//!--- lekéri a valós koordinátáit egy palya koordinátának
Vector2 getCoord(Palya palya, Vector2 pos_in_palya);

//!--- lekéri egy el hosszát a páyában
int getEl(Palya palya);

#endif // MAP_H_INCLUDED
