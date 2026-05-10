#include "objects.h"
#include "map.h"
#include <stdio.h>
#include "debugmalloc.h"

void addObject(Palya *p, Object ob) {
	p->layer1[ob.pos.y][ob.pos.x] = ob;
}

void addFruit(Palya *p, Fruit ezt) {
	p->layer3[ezt.pos.y][ezt.pos.x] = ezt;
}

Fruit getFruit(Palya palya, Vector2 itt) {
	return palya.layer3[itt.y][itt.x];
}

void addfList(fList **ehhez, Fruit eztet) {
	fList *uj = (fList*)malloc(sizeof(fList)); //malloc ellenõrzés
	uj->elem = eztet;
	uj->kov = *ehhez;
	*ehhez = uj;
}

fList *removefList(fList *ebbol, int id) {
	if(ebbol == NULL) return NULL;
	fList *mozgo = ebbol;
	fList *elozo = NULL;
	while(mozgo != NULL && mozgo->elem.id != id) {
		elozo = mozgo;
		mozgo = mozgo->kov;
	}
	if(elozo == NULL) {
		fList *uj = mozgo->kov;
		free(mozgo);
		return uj;
	}
	elozo->kov = mozgo->kov;
	free(mozgo);
	return ebbol;

}


void loadFruit(Palya *palya) {
	for(int i = 0; i < palya->meret; i++) {
		for(int j = 0; j < palya->meret; j++) {
			addFruit(palya, (Fruit){.type = ROTTEN, .pos = (Vector2){i, j}});
		}
	}
	fList *mozgo = palya->fruits[palya->f_state];
	while(mozgo != NULL) {
		addFruit(palya, (Fruit){.type = mozgo->elem.type, .pos = mozgo->elem.pos, .id = mozgo->elem.id});
		mozgo = mozgo->kov;
	}
}


bool fineFruit(Palya palya) {
	for(int i = 0; i < palya.meret; i++) {
		for(int j = 0; j < palya.meret; j++) {
			if(getFruit(palya, (Vector2){i, j}).type != ROTTEN) return false;
		}
	}
	return true;
}
