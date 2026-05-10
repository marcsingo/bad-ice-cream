#ifndef FUNCTIONS_H_INCLUDED
#define FUNCTIONS_H_INCLUDED

#include <stdbool.h>
#include <string.h>

typedef struct Vector2 {int x, y;} Vector2;

//!--- vektorok összege vagy különbsége
Vector2 M(Vector2 a, char m , Vector2 b);

//!--- vektorok skalárral való szorzása vagy osztása
Vector2 Sz(int a, char m, Vector2 b);

//!--- igazat ad ha két vektor egyenlõ
bool E(Vector2 a, Vector2 b);

//!--- érték adó vektorokra
void Ertek(Vector2 *a, Vector2 b);

//!--- két vektor közi távolságot határozza meg
double tavolsag(Vector2 a, Vector2 b);

//!--- egy szám karaktereinek a számát határozza meg - nem használom
int intLen(int szam);

//!--- egy vektor koordinátáit cseréli fel, de visszatérési értékként
Vector2 csere(Vector2 a);

//!--- egységvektort ad vissza
//!--- 0 - null, 1 - fel, 2 - jobbra, 3 - le, 4 - balra
//!--- ha ezeknél nagyobb a madulóját veszi
Vector2 emux(int n);

//!--- irány multiplxer, egy egységvektorról eldönti melyik irány áll (0, 1, ...)
int imux(Vector2 ezt);

//!--- egy strinhez rendel egy színt, nem használom
int const colors(char *be);

//int vector2Absz(Vector2 a);

#endif // FUNCTIONS_H_INCLUDED
