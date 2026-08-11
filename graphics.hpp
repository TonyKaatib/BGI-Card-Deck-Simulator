#pragma once

#ifndef GRAPHICS_HPP
#define GRAPHICS_HPP

#include "card.hpp"
#include <graphics.h>

static const int CARD_X0 = 20;
static const int CARD_STEP = 22;

void DrawCardShapeAtX(int x, int y_offset = 0) {
    int cardpoly[32];

    cardpoly[0] = x;      cardpoly[1] = 380 + y_offset;
    cardpoly[2] = x;      cardpoly[3] = 220 + y_offset;
    cardpoly[4] = x + 1;  cardpoly[5] = 219 + y_offset;
    cardpoly[6] = x + 2;  cardpoly[7] = 218 + y_offset;
    cardpoly[8] = x + 3;  cardpoly[9] = 217 + y_offset;
    cardpoly[10] = x + 103; cardpoly[11] = 217 + y_offset;
    cardpoly[12] = x + 104; cardpoly[13] = 218 + y_offset;
    cardpoly[14] = x + 105; cardpoly[15] = 219 + y_offset;
    cardpoly[16] = x + 106; cardpoly[17] = 220 + y_offset;
    cardpoly[18] = x + 106; cardpoly[19] = 380 + y_offset;
    cardpoly[20] = x + 105; cardpoly[21] = 381 + y_offset;
    cardpoly[22] = x + 104; cardpoly[23] = 382 + y_offset;
    cardpoly[24] = x + 103; cardpoly[25] = 383 + y_offset;
    cardpoly[26] = x + 3;   cardpoly[27] = 383 + y_offset;
    cardpoly[28] = x + 2;   cardpoly[29] = 382 + y_offset;
    cardpoly[30] = x + 1;   cardpoly[31] = 381 + y_offset;

    fillpoly(16, cardpoly);
}

void DrawCardOutlineAtX(int x, int y_offset = 0) {
    int cardpoly[32];

    cardpoly[0] = x;      cardpoly[1] = 380 + y_offset;
    cardpoly[2] = x;      cardpoly[3] = 220 + y_offset;
    cardpoly[4] = x + 1;  cardpoly[5] = 219 + y_offset;
    cardpoly[6] = x + 2;  cardpoly[7] = 218 + y_offset;
    cardpoly[8] = x + 3;  cardpoly[9] = 217 + y_offset;
    cardpoly[10] = x + 103; cardpoly[11] = 217 + y_offset;
    cardpoly[12] = x + 104; cardpoly[13] = 218 + y_offset;
    cardpoly[14] = x + 105; cardpoly[15] = 219 + y_offset;
    cardpoly[16] = x + 106; cardpoly[17] = 220 + y_offset;
    cardpoly[18] = x + 106; cardpoly[19] = 380 + y_offset;
    cardpoly[20] = x + 105; cardpoly[21] = 381 + y_offset;
    cardpoly[22] = x + 104; cardpoly[23] = 382 + y_offset;
    cardpoly[24] = x + 103; cardpoly[25] = 383 + y_offset;
    cardpoly[26] = x + 3;   cardpoly[27] = 383 + y_offset;
    cardpoly[28] = x + 2;   cardpoly[29] = 382 + y_offset;
    cardpoly[30] = x + 1;   cardpoly[31] = 381 + y_offset;

    drawpoly(16, cardpoly);
}

void DrawCardBackAtX(int x, int y_offset = 0) {
    setbkcolor(RED);
    setfillstyle(XHATCH_FILL, WHITE);
    setcolor(WHITE);
    DrawCardShapeAtX(x, y_offset);
    setfillstyle(SOLID_FILL, BLACK);
    setbkcolor(BLACK);
}

void DrawCardFrontAtX(int x, int y_offset = 0) {
    setbkcolor(BLUE);
    setfillstyle(SOLID_FILL, WHITE);
    setcolor(WHITE);
    DrawCardShapeAtX(x, y_offset);
    setfillstyle(SOLID_FILL, BLACK);
    setbkcolor(BLACK);
    setcolor(RED);
    DrawCardOutlineAtX(x, y_offset);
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
    outtextxy(x + 1, y, txt);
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

void DrawInsertionMarker(int i_index){
	int x = CARD_X0 + (CARD_STEP + 1) * i_index;
	setcolor(YELLOW);
	setlinestyle(SOLID_LINE, 0, THICK_WIDTH);
	line(x, 205, x, 395);
	line(x - 5, 205, x + 5, 205);
	line(x - 5, 395, x + 5, 395);
	setlinestyle(SOLID_LINE, 0, NORM_WIDTH);
}

void DrawCard(int n, int rank, int suit, int face_up, bool selected = false, int y_offset = 0) {
    int x = n + CARD_X0 + CARD_STEP * n;

	if(face_up == 1){
		DrawCardFrontAtX(x, y_offset);
		
		int color = isRedSuit(suit) ? RED : BLACK;
	    setcolor(color);
	    setfillstyle(SOLID_FILL, color);
	
	    DrawRankText(rank, x + 8, 224 + y_offset);
	    DrawSuitSymbol(suit, x + 22, 236 + y_offset, 8);
	    DrawSuitSymbol(suit, x + 53, 300 + y_offset, 24);
	} else DrawCardBackAtX(x, y_offset);
	
	if (selected) {
	    setcolor(YELLOW);
	    setlinestyle(SOLID_LINE, 0, THICK_WIDTH);
	    DrawCardOutlineAtX(x, y_offset);
	    setlinestyle(SOLID_LINE, 0, NORM_WIDTH);
	}
}

void DrawDeck(const vector<Card>& h) {
    for (int i = 0; i < 52; i++) {
        DrawCard(i, h[i].rank, h[i].suit, h[i].face_up);
    }
}

void DrawDeck(const vector<Card>& h, int s_index) {
    for (int i = 0; i < 52; i++) {
        DrawCard(i, h[i].rank, h[i].suit, h[i].face_up, i == s_index);
    }
}

void DrawDeck(const vector<Card>& h, int s_index, int l_index) {
    for (int i = 0; i < 52; i++) {
        DrawCard(i, h[i].rank, h[i].suit, h[i].face_up, i >= s_index && i <= l_index);
    }
}

void DrawDeckControlled(const vector<Card>& h, int s_index, int i_index) {
    for (int i = 0; i < 52; i++) {
    	int y_offset = (i == s_index) ? -36 : 0;
        DrawCard(i, h[i].rank, h[i].suit, h[i].face_up, i == s_index, y_offset);
    }
    DrawInsertionMarker(i_index);
}

void DrawDeckControlled(const vector<Card>& h, int s_index, int l_index, int i_index) {
    for (int i = 0; i < 52; i++) {
    	int y_offset = (i >= s_index && i <= l_index) ? -36 : 0;
        DrawCard(i, h[i].rank, h[i].suit, h[i].face_up, i >= s_index && i <= l_index, y_offset);
    }
    DrawInsertionMarker(i_index);
}

//-Text-//

char arrow[2] = "V";
char selection[18] = "Selected card: ";

int pos = 1;
bool in_selection_range(){
	return pos >= 1 && pos <= 52;
}

void displayinfo(bool moving_card, int first_index, int last_index, int insert_index){
	char pos_text[80];
	if (moving_card) {
	    	sprintf(pos_text, "Selection: %d-%d  Insert space: %d", first_index + 1, last_index + 1, insert_index);
		} else if (first_index != last_index) {
	    	sprintf(pos_text, "Selection: %d-%d", first_index + 1, last_index + 1);
		} else if (in_selection_range()) {
	    	sprintf(pos_text, "Position: %d", pos);
		} else {
	    	sprintf(pos_text, "Position: none");
		}
    setbkcolor(GREEN);
    setcolor(WHITE);
    outtextxy(getmaxx() / 2, 128, pos_text);
}

void displaycardname(const Card_Deck& deck, int first_index, int last_index){
char card_text[80];
	if (first_index != last_index) {
		sprintf(card_text, "Cards: %s ... %s", cardToString(deck[first_index]).c_str(), cardToString(deck[last_index]).c_str());
	} else if (in_selection_range()) {
		int selected_index = pos - 1;
		sprintf(card_text, "Card: %s", cardToString(deck[selected_index]).c_str());
	} else {
		sprintf(card_text, "Card: none");
	}
	setbkcolor(GREEN);
	setcolor(WHITE);
	outtextxy(getmaxx() / 2, 158, card_text);
}

void displayselection(bool card_selected, int s_index, int l_index, int i_index){
	if (!in_selection_range()) {
		return;
	}

	int x = CARD_X0 + (CARD_STEP + 1) * s_index;
	int y = 194;
	
	setbkcolor(GREEN);
	setcolor(WHITE);

	if (card_selected) {
		x = CARD_X0 + (CARD_STEP + 1) * i_index;
		y = 190;
		settextjustify(CENTER_TEXT, TOP_TEXT);
		outtextxy(x, y, arrow);
	} else {
		settextjustify(LEFT_TEXT, TOP_TEXT);
		outtextxy(x + 7, y, arrow);
		if (s_index != l_index) {
			int right_x = CARD_X0 + (CARD_STEP + 1) * l_index + CARD_STEP / 2;
			settextjustify(CENTER_TEXT, TOP_TEXT);
			outtextxy(right_x, y, arrow);
		}
	}
	settextjustify(CENTER_TEXT, TOP_TEXT);	
}

void displaykeycontrol1(){
	char key_controls[200] = "SPACE - Select/Insert | Q/E - Move selection | S - Random Shuffle | R - Reset";
	settextjustify(LEFT_TEXT, TOP_TEXT);
	outtextxy(20, 450, key_controls);
}

void displaykeycontrol2(){
	char key_controls[200] = "Z - Left Hand Riffle Shuffle | X - Right Hand Riffle Shuffle | C - Random Riffle Shuffle";
	settextjustify(LEFT_TEXT, TOP_TEXT);
	outtextxy(20, 470, key_controls);
}

void displaymousecontrol(){
	char mouse_controls[200] = "LB - Select card | LSHIFT+LB - Select range | RB - Insert";
	settextjustify(RIGHT_TEXT, TOP_TEXT);
	outtextxy(getmaxx() - 20, 450, mouse_controls);
}
#endif // !GRAPHICS_HPP
