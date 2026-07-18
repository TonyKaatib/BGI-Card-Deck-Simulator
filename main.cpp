#include "graphics.hpp"
#include <stdlib.h>
#include <stdio.h>
#include <conio.h>

int main(){
	//int g_driver = DETECT, g_mode, error_code;
	Card_Deck deck_52 = createStandardDeck();
	char* driver_name;
	initwindow(1024, 768, "Card Deck Simulator");
	int x = 0;
	setbkcolor(GREEN);
	/*error_code = graphresult();
	if(error_code != grOk){
		printf("Graphics error: %s\n", grapherrormsg(error_code));
		printf("Press any key to halt:");
		getch();
		exit(1);
	}*/
	
	cleardevice();
	//setcolor(getmaxcolor());
	driver_name = getdrivername();
	//settextjustify(CENTER_TEXT, CENTER_TEXT);
	outtextxy(getmaxx() / 2, getmaxy() / 2, driver_name);
	/*for (int i = 0; i < 52; i++){
		DrawCardBackAtX(36 + (i * 16));
	}*/
	setCardFace(deck_52, 2, false);
	DrawDeck(deck_52);
	getch();
	cleardevice();
	return 0;
}