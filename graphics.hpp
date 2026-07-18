#pragma once

#ifndef GRAPHICS_HPP
#define GRAPHICS_HPP

#include "card.hpp"
#include <graphics.h>

static const int CARD_X0 = 20;
static const int CARD_STEP = 16;

void DrawCardShapeAtX(int x) {
    int cardpoly[32];

    cardpoly[0] = x;      cardpoly[1] = 380;
    cardpoly[2] = x;      cardpoly[3] = 220;
    cardpoly[4] = x + 1;  cardpoly[5] = 219;
    cardpoly[6] = x + 2;  cardpoly[7] = 218;
    cardpoly[8] = x + 3;  cardpoly[9] = 217;
    cardpoly[10] = x + 103; cardpoly[11] = 217;
    cardpoly[12] = x + 104; cardpoly[13] = 218;
    cardpoly[14] = x + 105; cardpoly[15] = 219;
    cardpoly[16] = x + 106; cardpoly[17] = 220;
    cardpoly[18] = x + 106; cardpoly[19] = 380;
    cardpoly[20] = x + 105; cardpoly[21] = 381;
    cardpoly[22] = x + 104; cardpoly[23] = 382;
    cardpoly[24] = x + 103; cardpoly[25] = 383;
    cardpoly[26] = x + 3;   cardpoly[27] = 383;
    cardpoly[28] = x + 2;   cardpoly[29] = 382;
    cardpoly[30] = x + 1;   cardpoly[31] = 381;

    fillpoly(16, cardpoly);
}

void DrawCardOutlineAtX(int x) {
    int cardpoly[32];

    cardpoly[0] = x;      cardpoly[1] = 380;
    cardpoly[2] = x;      cardpoly[3] = 220;
    cardpoly[4] = x + 1;  cardpoly[5] = 219;
    cardpoly[6] = x + 2;  cardpoly[7] = 218;
    cardpoly[8] = x + 3;  cardpoly[9] = 217;
    cardpoly[10] = x + 103; cardpoly[11] = 217;
    cardpoly[12] = x + 104; cardpoly[13] = 218;
    cardpoly[14] = x + 105; cardpoly[15] = 219;
    cardpoly[16] = x + 106; cardpoly[17] = 220;
    cardpoly[18] = x + 106; cardpoly[19] = 380;
    cardpoly[20] = x + 105; cardpoly[21] = 381;
    cardpoly[22] = x + 104; cardpoly[23] = 382;
    cardpoly[24] = x + 103; cardpoly[25] = 383;
    cardpoly[26] = x + 3;   cardpoly[27] = 383;
    cardpoly[28] = x + 2;   cardpoly[29] = 382;
    cardpoly[30] = x + 1;   cardpoly[31] = 381;

    drawpoly(16, cardpoly);
}

void DrawCardBackAtX(int x) {
    setbkcolor(RED);
    setfillstyle(XHATCH_FILL, WHITE);
    setcolor(WHITE);
    DrawCardShapeAtX(x);
    setfillstyle(SOLID_FILL, BLACK);
    setbkcolor(BLACK);
}

void DrawCardFrontAtX(int x) {
    setbkcolor(BLUE);
    setfillstyle(SOLID_FILL, WHITE);
    setcolor(WHITE);
    DrawCardShapeAtX(x);
    setfillstyle(SOLID_FILL, BLACK);
    setbkcolor(BLACK);
    setcolor(RED);
    DrawCardOutlineAtX(x);
}

void DrawA(int x, int y, int s) {
    int left[8] = {
        x, y + s,
        x + s/6, y + s,
        x + s/2, y,
        x + s/3, y
    };
    fillpoly(4, left);

    int right[8] = {
        x + s/2, y,
        x + 5*s/6, y + s,
        x + s, y + s,
        x + 2*s/3, y
    };
    fillpoly(4, right);

    int bar[8] = {
        x + s/4, y + s/2,
        x + 3*s/4, y + s/2,
        x + 3*s/4, y + 2*s/3,
        x + s/4, y + 2*s/3
    };
    fillpoly(4, bar);
}

const char* rankText(int rank) {
    switch(rank) {
        case 1:  return "A";
        case 11: return "J";
        case 12: return "Q";
        case 13: return "K";
        default: return "";
    }
}

void DrawRankText(int rank, int x, int y) {
    char txt[3] = {0};

    if (rank == 1) {
        DrawA(x, y, 18);
        return;
    }

    if (rank >= 2 && rank <= 10) sprintf(txt, "%d", rank);
    else sprintf(txt, "%s", rankText(rank));

    setbkcolor(WHITE);
    outtextxy(x, y, txt);
}

void DrawHearts(int x, int y, int s) {
    fillellipse(x - s/2, y - s/3, s/2, s/2);
    fillellipse(x + s/2, y - s/3, s/2, s/2);
    int p[6] = { x - s, y - s/4, x + s, y - s/4, x, y + s };
    fillpoly(3, p);
}

void DrawDiamonds(int x, int y, int s) {
    int p[8] = { x, y - s, x + s, y, x, y + s, x - s, y };
    fillpoly(4, p);
}

void DrawClubs(int x, int y, int s) {
    fillellipse(x, y - s/2, s/2, s/2);
    fillellipse(x - s/2, y + s/6, s/2, s/2);
    fillellipse(x + s/2, y + s/6, s/2, s/2);
    int p[6] = { x - 4, y, x + 4, y, x, y + s };
    fillpoly(3, p);
}

void DrawSpades(int x, int y, int s) {
    int p[6] = { x, y - s, x + s, y, x - s, y };
    fillpoly(3, p);
    fillellipse(x - s/2, y, s/2, s/2);
    fillellipse(x + s/2, y, s/2, s/2);
    int t[6] = { x - 4, y, x + 4, y, x, y + s };
    fillpoly(3, t);
}

void DrawSuitSymbol(int suit, int x, int y, int size) {
    if (suit == 1) DrawHearts(x, y, size);
    if (suit == 2) DrawDiamonds(x, y, size);
    if (suit == 3) DrawClubs(x, y, size);
    if (suit == 4) DrawSpades(x, y, size);
}

void DrawCard(int n, int rank, int suit, int face_up) {
    int x = n + CARD_X0 + CARD_STEP * n;

	if(face_up == 1){
		DrawCardFrontAtX(x);
		
		int color = isRedSuit(suit) ? RED : BLACK;
	    setcolor(color);
	    setfillstyle(SOLID_FILL, color);
	
	    DrawRankText(rank, x + 8, 224);
	    DrawSuitSymbol(suit, x + 22, 236, 8);
	    DrawSuitSymbol(suit, x + 53, 300, 24);
	} else DrawCardBackAtX(x);
}

void DrawDeck(const vector<Card>& h) {
    for (int i = 0; i < 52; i++) {
        DrawCard(i, h[i].rank, h[i].suit, h[i].face_up);
    }
}

#endif // !GRAPHICS_HPP