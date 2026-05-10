#ifndef INTERFACE_H_INCLUDED
#define INTERFACE_H_INCLUDED

#include <SDL.h>
#include <SDL2_gfxPrimitives.h>

#include "functions.h"
#include <stdbool.h>

//!--- színek
extern const int c_bezs;
extern const int c_barna;
extern const int c_hatterkek;
extern const int c_bkek;
extern const int c_vbarna;


//!--- listához szükséges adatok
typedef enum ElemType {
	DIV,
	BUTTON,
	TXT,
	IMG,

	NOTFOUND,
	ENDELEMENTS,
	SPAM
} ElemType;

void d_write(char *text, int s, Vector2 p1, Vector2 p2, int r, int g, int b);

typedef struct Elem {
	ElemType type;
	char id[100];

	Vector2 a;
	Vector2 b;

	int backgroundColor;
	char schowText[200];

	int int_value;
	bool bool_value;


} Elem;

//!--- egy elem címével tér vissza, egy jelenetbõl, id alapján
Elem *getElem(Elem *e, char *id);

//!--- nem használatos függvények
int *getInt(Elem *e, char *id);

bool *getBool(Elem *e, char *id);
//!--- ---

//!--- egy jelenet adatait megjeleníti
void schowScene(Elem *s);

//!--- csak egy elemet jelenít meg
void schowElem(Elem elem);

//!--- interakcióhoz szükséges függények, click, hover stb...
//!--- igaz ha megtörténik a funkció
bool clickBtn(SDL_Event event, Elem e, char *id);

bool hoverBtn(Elem e, char *id);

//!--- egy elem id-ja megegyezik e az átadott értékkel
bool isId(Elem elem, char *id);



#endif // INTERFACE_H_INCLUDED
