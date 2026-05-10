#include "functions.h"
#include <math.h>

//!********************************************************************************************************************************************************
//!---------------------------------------------------------------------FUNCTIONS--------------------------------------------------------------------------
//!********************************************************************************************************************************************************


Vector2 M(Vector2 a, char m , Vector2 b) {
    Vector2 temp;
    switch(m) {
        case '+': temp = (Vector2){a.x+b.x, a.y+b.y}; break;
        case '-': temp = (Vector2){a.x-b.x, a.y-b.y}; break;
    }
    return temp;
}

Vector2 Sz(int a, char m, Vector2 b) {
        Vector2 temp;
    switch(m) {
        case '*': temp = (Vector2){a*b.x, a*b.y}; break;
        case '/': temp = (Vector2){b.x/a, b.y/a}; break;
    }
    return temp;
}

bool E(Vector2 a, Vector2 b) {
	return a.x == b.x && a.y == b.y;
}

void Ertek(Vector2 *a, Vector2 b) {
	a->x = b.x;
	a->y = b.y;
}

double tavolsag(Vector2 a, Vector2 b) {
	Vector2 temp = M(a, '-', b);
	return sqrt(pow(temp.x, 2) + pow(temp.y, 2));

}

int intLen(int szam) {
	int len = 0;
	while(szam > pow(10, len++));
	return len;
}

Vector2 csere(Vector2 a) {
	return (Vector2){a.y, a.x};
}

Vector2 emux(int n) {
	n %= 5;
	switch(n) {
		case 0: return (Vector2){0, 0};
		case 1: return (Vector2){0, -1};
		case 2: return (Vector2){1, 0};
		case 3: return (Vector2){0, 1};
		case 4: return (Vector2){-1, 0};
	}
	return (Vector2){0, 0};
}

int imux(Vector2 ezt) {
	if(E(ezt, (Vector2){0, 0})) return 0;
	else if(E(ezt, (Vector2){0, -1})) return 1;
	else if(E(ezt, (Vector2){1, 0})) return 2;
	else if(E(ezt, (Vector2){0, 1})) return 3;
	else if(E(ezt, (Vector2){-1, 0})) return 4;
	return -1;
}

int const colors(char *be) {
	int szin = 0;

	if(strcmp(be, "bezs") == 0) szin = 0xF8F2E2ff;
	else if(strcmp(be, "barna") == 0) szin = 0xA67711ff;
	else if(strcmp(be, "hatterKek") == 0) szin = 0xF6FEFEff;

	return szin;
}

//int vector2Absz(Vector2 a) {
//	return sqrt(pow(a.x, 2) + pow(a.y, 2));
//}
