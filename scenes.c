#include "scenes.h"

#include <SDL.h>
#include <SDL2_gfxPrimitives.h>
#include <SDL_image.h>

#include "window.h"
#include "map.h"
#include "objects.h"
#include "entity.h"

#include "functions.h"
#include "interface.h"
#include <stdbool.h>
#include <stdio.h>
#include <dirent.h>

#include "images.h"

#include "debugmalloc.h"
#include <string.h>


Elem *temp = NULL;
static int lenTemp = 0;

Elem *hatter = NULL;
static int lenHatter = 0;

Elem *levels_b = NULL;
static int lenLevels = 0;

Elem *tasz = NULL;
int lenTasz = 0;

static void addTemp(char mihez, Elem ezt) {
	if(mihez == 't') {
		if(temp == NULL) {
			lenTemp += 2;
			temp = (Elem*)malloc((lenTemp)*sizeof(Elem));
			temp[0] = ezt;
			temp[1] = (Elem){.type = ENDELEMENTS};
		} else {
			(lenTemp)++;
			Elem *uj = (Elem*)malloc((lenTemp)*sizeof(Elem));
			for(int i = 0; i < lenTemp-1; i++) uj[i] = temp[i];
			uj[(lenTemp)-2] = ezt;
			uj[(lenTemp)-1] = (Elem){.type = ENDELEMENTS};
			free(temp);
			temp = uj;
		}

	} else if(mihez == 'h') {
		if(hatter == NULL) {
			lenHatter += 2;
			hatter = (Elem*)malloc((lenHatter)*sizeof(Elem));
			hatter[0] = ezt;
			hatter[1] = (Elem){.type = ENDELEMENTS};
		} else {
			(lenHatter)++;
			Elem *uj = (Elem*)malloc((lenHatter)*sizeof(Elem));
			for(int i = 0; i < lenHatter-1; i++) uj[i] = hatter[i];
			uj[(lenHatter)-2] = ezt;
			uj[(lenHatter)-1] = (Elem){.type = ENDELEMENTS};
			free(hatter);
			hatter = uj;
		}
	} else if (mihez == 'l') {
		if(levels_b == NULL) {
			lenLevels += 2;
			levels_b = (Elem*)malloc((lenLevels)*sizeof(Elem));
			levels_b[0] = ezt;
			levels_b[1] = (Elem){.type = ENDELEMENTS};
		} else {
			(lenLevels)++;
			Elem *uj = (Elem*)malloc((lenLevels)*sizeof(Elem));
			for(int i = 0; i < lenLevels-1; i++) uj[i] = levels_b[i];
			uj[(lenLevels)-2] = ezt;
			uj[(lenLevels)-1] = (Elem){.type = ENDELEMENTS};
			free(levels_b);
			levels_b = uj;
		}
	} else {
		if(tasz == NULL) {
			lenTasz += 2;
			tasz = (Elem*)malloc((lenTasz)*sizeof(Elem));
			tasz[0] = ezt;
			tasz[1] = (Elem){.type = ENDELEMENTS};
		} else {
			(lenTasz)++;
			Elem *uj = (Elem*)malloc((lenTasz)*sizeof(Elem));
			for(int i = 0; i < lenTasz-1; i++) uj[i] = tasz[i];
			uj[(lenTasz)-2] = ezt;
			uj[(lenTasz)-1] = (Elem){.type = ENDELEMENTS};
			free(tasz);
			tasz = uj;
		}
	}
}

void freeTemp(char mihez) {
	if(mihez == 't') {
		if(temp == NULL) return;
		free(temp);
		lenTemp = 0;
		temp = NULL;
	} else if(mihez == 'h') {
		if(hatter == NULL) return;
		free(hatter);
		lenHatter= 0;
		hatter = NULL;
	} else if(mihez == 'l') {
		if(levels_b == NULL) return;
		free(levels_b);
		lenLevels= 0;
		levels_b = NULL;
	} else {
		if(tasz	 == NULL) return;
		free(tasz);
		lenTasz= 0;
		tasz = NULL;
	}
}

static bool ready = false;

Elem main_menu[] = {

	{IMG, "main_menu_kep.png", (Vector2){160, 50}, (Vector2){480, 475}, 0},
	{DIV, "gombok", (Vector2){150, 600}, (Vector2){650, 850}, 0},
	{DIV, "alma", (Vector2){100, 100}, (Vector2){200, 200}, 0},
	{BUTTON, "play", (Vector2){200, 600}, (Vector2){600, 666}, 0xff000000, "PLAY"},
	{BUTTON, "dics", (Vector2){200, 666}, (Vector2){600, 733}, 0xff000000, "SCORES"},
//	{BUTTON, "quit", (Vector2){200, 733}, (Vector2){600, 800}, 0x00ff0000, "QUIT"},

	{ENDELEMENTS}

};

Elem scores[] = {
	{DIV, "cimDiv", (Vector2){50, 20}, (Vector2){750, 70}, 0},
	{TXT, "name", (Vector2){50, 20}, (Vector2){400, 70}, 0, "NAME", .int_value = 32},
	{TXT, "score", (Vector2){400, 20}, (Vector2){750, 70}, 0, "SCORE", .int_value = 32},
	{DIV, "name_back", (Vector2){50, 140}, (Vector2){750, 810}, 0, "SCORE", .int_value = 32},
	{DIV, "backToMenuDIV", (Vector2){270, 840}, (Vector2){530, 890}, 0},
	{BUTTON, "backToMenu", (Vector2){270, 840}, (Vector2){530, 890}, 0, "B A C K"},


	{ENDELEMENTS}
};

Elem add_score[] = {
	{DIV, "name_box", {150, 150}, {650, 225}, 0xF8F2E2ff},
	{TXT, "name", {150, 150}, {650, 250}, 0, "name", .int_value = 36},


	{ENDELEMENTS}
};

Elem single_multi_player[] = {
	{BUTTON, "single", (Vector2){100, 100}, (Vector2){350, 200}, 0xe8effaff, "SINGLEPLAYER"},
	{BUTTON, "multi", (Vector2){450, 100}, (Vector2){700, 200}, 0xe8effaff, "MULTIPLAYER"},
	{ENDELEMENTS}
};

Elem choose_level[] = {
	{ENDELEMENTS}
};


///játékohoz szükséges változók
static bool start = false;
static bool end = false;
static bool moveing = true;
static bool end_ani = false;

static int score = 0;
static int time = 0;

static int beuszo_szam = 30;
static Vector2 ds;

Elem game[] = {
//	{DIV, "hatter", {0, 0}, {800, 900}, 0xF6FEFEff},
	{DIV, "frutok", {425, 825}, {775, 875}, 0},
	{BUTTON, "exit", {10, 850}, {110, 880}, 0x67a9d7ff, "exit"},

	{DIV, "idozito", {150, 825}, {400, 875}, 0},
	{TXT, "idozito", {150, 800}, {400, 900}, 0, "00 : 00", .int_value = 44},

	{DIV, "beuszo", {200, 1000}, {600, 1180}, 0},
	{BUTTON, "backToMenu", {200, 1050}, {600, 1080}, 0, "main menu"},
	{BUTTON, "backToLvls", {200, 1080}, {600, 1110}, 0, "levels"},
	{BUTTON, "restart", {200, 1080}, {600, 1110}, 0, "restart"},
	{BUTTON, "addScore", {200, 1125}, {600, 1155}, 0, "add to scoreboard"},
	{TXT, "finalScore", {200, 1000}, {600, 1050}, 0, .int_value = 26},


	{ENDELEMENTS}
};


void allScene(Scenes *scene, SDL_Event event, Palya *palya) {
		switch((*scene)) {

			case MAIN_MENU:              scenes_MAIN_MENU            (scene, event, palya); break;
			case SINGLE_MULTI_PLAYER:    scenes_SINGLE_MULTI_PLAYER  (scene, event, palya); break;
			case CHOOSE_LEVEL:           scenes_CHOOSE_LEVEL         (scene, event, palya); break;
			case GAME:		             scenes_GAME                 (scene, event, palya); break;
			case SCORES:				 scenes_SCORES			     (scene, event, palya); break;
			case ADD_SCORE:				 scenes_ADD_SCORE 			 (scene, event, palya); break;
			default: break;
        }
}

void scenes_init() {

		/// levels betöltése
		DIR *d = opendir("levels");
		if(d == NULL) {
			perror("Nem sikerült megnyitni a levels mappat");
		} else {
			struct dirent *dir;
			int k = 0;
			int l = 0;
			while((dir = readdir(d)) != NULL) {
				if(strcmp(dir->d_name, ".") == 0 || strcmp(dir->d_name, "..") == 0) continue;

				Elem korte;
				korte.type = DIV;
				korte.backgroundColor = 0;
				korte.a = (Vector2){60 + (k%6)*120, 60 + l * 120};
				korte.b = (Vector2){60 + (k%6) * 120 + 50, 60 + l * 120 +50};

				addTemp('l', korte);

				Elem alma;

				itoa(k+1, alma.id, 10);
				itoa(k+1, alma.schowText, 10);

				alma.type = BUTTON,
				alma.a = (Vector2){60 + (k%6)*120, 60 + l * 120},
				alma.b = (Vector2){60 + (k%6) * 120 + 50, 60 + l * 120 +50},
				alma.backgroundColor = 0,

				addTemp('l', alma);

				k++;
				if(k%6 == 0) l++;
				if(l%6 == 0) l = 0;
			}
			closedir(d);

		}

		/// háttér generálása
		int meret = 65;

		int a = WIDTH/(meret + 30);
		int b = HEIGHT/(meret + 30);
		int mx = (WIDTH%meret)/a;
		int my = (HEIGHT%meret)/b;


		Elem l;
		l.type = DIV;
		strcpy(l.id, "hatter");
		l.a = (Vector2){0, 0};
		l.b = (Vector2){800, 900};
		l.backgroundColor = 0xF6FEFEff;
		addTemp('h', l);


		char *target = "hatter_ho.png";

		for(int i = 0; i < b; i++) {
			for(int j = 0; j < a; j++) {

				Elem k;
				k.type = IMG;
				strcpy(k.id, target);
				if(i%2 == 0)
				k.a = (Vector2){j*meret + mx + j*(meret+30) - 10, i*meret+my + i*(meret+30)};
				else
				k.a = (Vector2){j*meret + mx + (meret+30) + j*(meret+30) - 10, i*meret+my + i*(meret+30)};

				k.b = (Vector2){meret, meret};

				addTemp('h', k);
			}
		}




		///billenytűzet generálása

			addTemp('b', (Elem){
						.type = DIV,
						.id = "tarto",
						.backgroundColor = 0xE1D9C2ff,
						.a = (Vector2){100, 475},
						.b = (Vector2){700, 870},
					});
			addTemp('b', (Elem){
						.type = DIV,
						.backgroundColor = 0,
						.a = (Vector2){575, 800},
						.b = (Vector2){680, 840},
					});
			addTemp('b', (Elem){
						.type = BUTTON,
						.id = "delete",
						.backgroundColor = 0,
						.a = (Vector2){575, 800},
						.b = (Vector2){680, 840},
						.schowText = "DEL",
					});
			addTemp('b', (Elem){
						.type = DIV,
						.backgroundColor = 0,
						.a = (Vector2){575, 400},
						.b = (Vector2){680, 440},
					});
			addTemp('b', (Elem){
						.type = BUTTON,
						.id = "save",
						.backgroundColor = 0,
						.a = (Vector2){575, 400},
						.b = (Vector2){680, 440},
						.schowText = "SAVE",
					});
			addTemp('b', (Elem){
						.type = DIV,
						.backgroundColor = 0,
						.a = (Vector2){100, 400},
						.b = (Vector2){205, 440},
					});
			addTemp('b', (Elem){
						.type = BUTTON,
						.id = "back",
						.backgroundColor = 0,
						.a = (Vector2){100, 400},
						.b = (Vector2){205, 440},
						.schowText = "BACK",
					});

		for(int i = 0; i + 'a' != '{'; i++) {

			char betu = i + 'A';
			Elem seged;
			seged.type = DIV;
			seged.backgroundColor = 0;
			seged.a = (Vector2){125 + (i%8)*75, i/8*100 + 500};
			seged.b = (Vector2){(i%8)*75 + 125 + 30, i/8*100 + 500 + 40};
			seged.id[0] = betu - 'A' + 'a';
			seged.id[1] = '\0';

			Elem seged2;
			seged2.type = BUTTON;
			seged2.backgroundColor = 0;
			seged2.a = (Vector2){125 + (i%8)*75, i/8*100 + 500};
			seged2.b = (Vector2){(i%8)*75 + 125 + 30, i/8*100 + 500 + 40};
			seged2.id[0] = betu;
			seged2.id[1] = '\0';
			seged2.schowText[0] = betu;
			seged2.schowText[1] = '\0';
//
			addTemp('b', seged);
			addTemp('b', seged2);
		}




}

void changeScene(Scenes *scene, Scenes erre, Palya *palya, bool withAnimation) {
	if(withAnimation) {
		for(int i = 0; i < HEIGHT; i+=3) {
			boxColor(getRen(), 0, 0, WIDTH, i, c_barna);
			SDL_RenderPresent(getRen());
//			SDL_Delay(1);
		}

		for(int i = HEIGHT; i >= 0; i-=30) {
				schowScene(hatter);

			switch(erre) {
				case MAIN_MENU: schowScene(main_menu); break;
				case SINGLE_MULTI_PLAYER: schowScene(single_multi_player); break;
				case CHOOSE_LEVEL: schowScene(levels_b); break;
				case SCORES: schowScene(scores); break;
				case ADD_SCORE: schowScene(add_score); break;
				case GAME: break;
				default: break;

			}
			ready = false;

//			if(erre != GAME) SDL_Delay(1);

			boxColor(getRen(), 0, HEIGHT, WIDTH, HEIGHT-i, c_barna);

			SDL_RenderPresent(getRen());
		}
	}
	freeTemp('t');
	ready = false;
	*scene = erre;
}




void scenes_MAIN_MENU(Scenes *scene, SDL_Event event, Palya *palya) {
	if(!ready) {
		schowScene(hatter);
		schowScene(main_menu);
		ready = true;
	}

	for(int i = 0; main_menu[i].type != ENDELEMENTS; i++) {
		if(clickBtn(event, main_menu[i], "play")) {
				changeScene(scene, SINGLE_MULTI_PLAYER, palya, true);
				return;
		}
		if(clickBtn(event, main_menu[i], "dics")) {
			changeScene(scene, SCORES, palya, true);
			return;
		}
	}
}

void scenes_SCORES(Scenes *scene, SDL_Event e, Palya *palya) {

	for(int i = 0; scores[i].type != ENDELEMENTS; i++) {
		if(clickBtn(e, scores[i], "backToMenu")) {
			changeScene(scene, MAIN_MENU, palya, true);
			return;
		}

	}

	if( ! ready ) {

		FILE *f = fopen("dicsoseglista.txt", "r");
		if(f == NULL)  {
				printf("Nem sikerült megnyitni a dicsoseglistat.");
				changeScene(scene, MAIN_MENU, palya, true);
				return;
		}
			char line[61];
			char szoveg[61][20];
			int k = 0;
			while(fgets(line, 60, f) != NULL) strcpy(szoveg[k++], line);

			for(int i = 0, l = k-1; i < k && k-10 <= l; i++, l--) {

				char name[51];
				char score[11];
				sscanf(szoveg[l], "%s %s", name, score);

				int c = 80;

				Elem temp1;
				temp1.a = (Vector2){0, (i+1)*70+c};
				temp1.b = (Vector2){400, (i+1)*70+30+c};
				temp1.type = TXT;
				strcpy(temp1.schowText, score);
				temp1.int_value = 32;
				temp1.backgroundColor = 0xffffffff;

				addTemp('t', temp1);

				Elem temp2;
				temp2.a = (Vector2){400, (i+1)*70+c};
				temp2.b = (Vector2){800, (i+1)*70+30+c};
				temp2.type = TXT;
				strcpy(temp2.schowText, name);
				temp2.int_value = 32;
				temp2.backgroundColor = 0xffffffff;

				addTemp('t', temp2);


			}

			fclose(f);

			schowScene(scores);
	schowScene(temp);



			ready = true;


	}
}

char name[13] = "";

void scenes_ADD_SCORE(Scenes *scene, SDL_Event e, Palya *palya) {

	if(!ready) {
		schowScene(tasz);
		ready = true;
	}

	for(int i = 0; tasz[i].type != ENDELEMENTS; i++) {
		if(clickBtn(e, tasz[i], tasz[i].id)) {
				if(!isId(tasz[i], "delete") && !isId(tasz[i], "back") && !isId(tasz[i], "save")) {

					if(strlen(name) < 12 && !isId(tasz[i], "delete")) {
								if(strcmp("name", name) == 0 )  {
									strcpy(name, tasz[i].id);
								} else {
									strcat(name, tasz[i].id);
								}
								strcpy(getElem(add_score, "name")->schowText, name);
					}

				}
					if(strlen(name) > 0 && isId(tasz[i], "delete")) {
							char seged[14] = "";
							int len = strlen(name);
							strncpy(seged, name, len-1);
							strcpy(name, seged);
							strcpy(getElem(add_score, "name")->schowText, name);
					}

			if(isId(tasz[i], "back")) {
				changeScene(scene, MAIN_MENU, palya, true);
				return;
			}
			if(isId(tasz[i], "save") && strlen(name) > 0) {

				FILE *d = fopen("dicsoseglista.txt", "r");
				if(d == NULL) perror("nem nyithato a dicsoseg d");

				char szoveg[60][21];
				char line[21];
				int k = 1;
				while(fgets(line, 60, d) != NULL) strcpy(szoveg[k++], line);
				strcpy(szoveg[0], "none");

				fclose(d);


				FILE *f = fopen("dicsoseglista.txt", "w");
				if(f == NULL) perror("Nem sikerult megnyitni a dicsoseget");

				bool tart = false;
				int new_score;
				for(int i = 0; i < k; i++) {
					char be_name[14];
					int be_score;
					sscanf(szoveg[i], "%d %s", &be_score, be_name);
					if(strcmp(name, be_name) == 0 && !tart) {
						tart = true;
						new_score = be_score + score;

						char seged[8];
						itoa(new_score, seged, 10);

						strcpy(szoveg[i], seged);
						strcat(szoveg[i], " ");
						strcat(szoveg[i], name);
						strcat(szoveg[i], "\n");
					}
				}
				if(!tart) {
					char seged[8];
					itoa(score, seged, 10);

					strcpy(szoveg[0], seged);
					strcat(szoveg[0], " ");
					strcat(szoveg[0], name);
					strcat(szoveg[0], "\n");
				}

				for(int i = 0; i < k-1; i++) {
					int be_score;
					int be_score_kov;;
					sscanf(szoveg[i], "%d", &be_score);
					sscanf(szoveg[i+1], "%d", &be_score_kov);
					if(strcmp(szoveg[i], "none") != 0) {
						if(be_score_kov < be_score) {
							char temp[25];
							strcpy(temp, szoveg[i+1]);
							strcpy(szoveg[i+1], szoveg[i]);
							strcpy(szoveg[i], temp);
						}
					}
				}

				for(int i = 0; i < k; i++) {
					if(strcmp(szoveg[i], "none") != 0)
					fprintf(f, szoveg[i]);
				}



				fclose(f);

				strcpy(name, "name");
				strcpy(getElem(add_score, "name")->schowText, name);

				changeScene(scene, MAIN_MENU, palya, true);
				return;
			}
		}
	}


	schowScene(add_score);
}

static int multi;

int getMulti() {
	return multi;
}

void scenes_SINGLE_MULTI_PLAYER(Scenes *scene, SDL_Event e, Palya *palya) {
	for(int i = 0; single_multi_player[i].type != ENDELEMENTS; i++) {
		if(clickBtn(e, single_multi_player[i], "single")) {
			multi = 1;
			changeScene(scene, CHOOSE_LEVEL, palya, true);
			return;
		}
		if(clickBtn(e, single_multi_player[i], "multi"))  {
			multi = 2;
			changeScene(scene, CHOOSE_LEVEL, palya, true);
			return;
		}
	}
}

void scenes_CHOOSE_LEVEL(Scenes *scene, SDL_Event e, Palya *palya) {


		for(int i = 0; levels_b[i].type != ENDELEMENTS; i++) {

			if(clickBtn(e, levels_b[i], levels_b[i].id)) {
				loadMap(palya, levels_b[i].id);
				changeScene(scene, GAME, palya, true);
				return;
			}
		}

}




static void kilep_game(Palya *palya, Scenes *scene, Scenes hova) {

		end = false;
		end_ani = false;
		start = false;
		moveing = true;
		time = 0;

		strcpy(getElem(game, "idozito")->schowText, "00 : 00");


		/// a jelenet egyes elemeinek alaphelyzetbe való állítása -> újrafuttatható
		*getElem(game, "beuszo") = (Elem){DIV, "beuszo", {200, 1000}, {600, 1180}, 0},
	    *getElem(game, "backToMenu") =  (Elem){BUTTON, "backToMenu", {200, 1050}, {600, 1080}, 0, "main menu"},
	    *getElem(game, "backToLvls") = (Elem){BUTTON, "backToLvls", {200, 1080}, {600, 1110}, 0, "levels"},
	    *getElem(game, "restart") = (Elem){BUTTON, "restart", {200, 1080}, {600, 1110}, 0, "restart"},
	    *getElem(game, "addScore") = (Elem) {BUTTON, "addScore", {200, 1125}, {600, 1155}, 0, "add to scoreboard"},
		*getElem(game, "finalScore") = (Elem){TXT, "finalScore", {200, 1000}, {600, 1050}, 0, .int_value = 26},

		beuszo_szam = 30;

		freePlayers();
		freeEnemys();
		freeIces();
		freePalya(palya);
		changeScene(scene, hova, palya, true);
}


void scenes_GAME(Scenes *scene, SDL_Event e, Palya *palya) {

	if(!start) {
			schowScene(game);
		generateMap(palya);
		SDL_RenderPresent(getRen());

					int xgy = 600 - 25*palya->f_meret;
		int ygy = 825;
for(int i = 0;  i < palya->f_meret; i++) {
			SDL_Rect src = {0, 0, 70, 70};
			SDL_Rect dest = {xgy, ygy, 50, 50};
			SDL_RenderCopy(getRen(),
							getFruitImg(palya->fruits[i]->elem.type-1),
							 &src, &dest);
			xgy+=50;
		}
//		SDL_Delay(500);
		start = true;
	}





	for(int i = 0; game[i].type != ENDELEMENTS; i++) {
		if((clickBtn(e, game[i], "exit") && start) || isDiedAllPlayers()) end = true;
		if(clickBtn(e, game[i], "backToMenu")) {kilep_game(palya, scene, MAIN_MENU); return;}
		if(clickBtn(e, game[i], "backToLvls")) {kilep_game(palya, scene, SINGLE_MULTI_PLAYER); return;}
		if(clickBtn(e, game[i], "addScore")) {kilep_game(palya, scene, ADD_SCORE); return;}
		if(clickBtn(e, game[i], "restart")) {kilep_game(palya, scene, GAME); loadMap(palya, palya->lvl); return;}
				if((time) % 1000 == 0 && moveing && isId(game[i], "idozito")) {
						strcpy(game[i].schowText, " ");
						int mp = (time / 1000) % 60;
						int perc = (time / 1000) / 60;

						char seged[20];
						char teljes[20];

						if(perc/10 == 0) strcpy(teljes, "0");
						else strcpy(teljes, "");

						itoa(perc, seged, 10);
						strcat(teljes, seged);

						strcat(teljes, " : ");

						if(mp / 10 == 0) strcat(teljes, "0");
						itoa(mp, seged, 10);
						strcat(teljes, seged);

						strcat( game[i].schowText, teljes);
						schowElem(game[i]);
				}
	}
				if(end) {
					if(!end_ani) {

						char segedC[20];

						itoa( score, segedC, 10);
						strcpy(getElem(game, "finalScore")->schowText, segedC);




						ds = Sz(beuszo_szam, '/', M((Vector2){200, 400}, '-', (Vector2){200, 1000}));

						end_ani = true;
						moveing = false;
					} else {
							if(beuszo_szam >= 0 && e.type == SDL_USEREVENT) {
								for(int i = 0; game[i].type != ENDELEMENTS; i++) {

									if(isId(game[i], "beuszo") || isId(game[i], "backToMenu") || (isId(game[i], "restart") && score == 0) ||
											(isId(game[i], "backToLvls") && score > 0 ) || isId(game[i], "addScore") || isId(game[i], "finalScore")) {

										game[i].a = M(game[i].a, '+', ds);
										game[i].b = M(game[i].b, '+', ds);

									}
								}
								beuszo_szam--;
							}

					}
				}


//	for(int i = 0; temp != NULL && temp[i].type != ENDELEMENTS; i++) {
//
//
//	}

	if(start) {
		testPlayers(e, *palya);
		if(e.type == SDL_USEREVENT) {
				boxColor(getRen(), 0, 0, 800, 800, c_hatterkek);
//			schowScene(hatter);
			if(end) {
				schowScene(hatter);
//		}
			}
			generateMap(palya);

			if(end) {schowScene(game);}


				movePlayers(palya);
				moveEnemys(palya);
				moveIces(palya);


			time += deltatime;
		}
	}


	if(fineFruit(*palya) && !end) {
		palya->f_state++;
		if(palya->f_state == palya->f_meret) {
//
			int szamit = palya->max_score - (time/1000);
			score = szamit;

			setWin();


			end = true;
		} else {
			loadFruit(palya);
		}
	}

}
