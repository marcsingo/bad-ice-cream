#ifndef OBJECTS_H_INCLUDED
#define OBJECTS_H_INCLUDED

#include <stdlib.h>
#include <stdbool.h>
#include "functions.h"
#include "map.h"

//!--- hozzáad egy elemet egy Fruitokból álló láncolt listához
void addfList(fList **ehhez, Fruit ezt);

//!--- töröl egy elemet egy listából
fList *removefList(fList *ebbol, int id);

//!--- palya fruit listájához adja
void addFruit(Palya *p, Fruit ezt);

//!--- lekér egy fruit értékét
Fruit getFruit(Palya palya, Vector2 itt);

//!--- betölti a következõ fruit listát az aktuális fruitba
void loadFruit(Palya *palya);

//!--- igazat ad ha az aktuális pályán minden gyümölcs össze van szedve
bool fineFruit(Palya palya);

//!--- hozzáad egy objectet a palyahoz
void addObject(Palya *p, Object ob);

#endif // OBJECTS_H_INCLUDED
