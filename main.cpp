#include "graphics.hpp"
#include "mouse.hpp"
#include <stdlib.h>
#include <stdio.h>
#include <conio.h>

static int program = 1;
int pos = 1;

static bool space_latch = true;
static bool right_latch = true;
static bool left_latch = true;
static bool f_latch = true;
static bool left_mouse_latch = true;
static bool right_mouse_latch = true;

bool in_selection_range(){
	return pos >= 1 && pos <= 52;
}

int cardx(int index){
	return CARD_X0 + (CARD_STEP + 1) * index;
}

int cardatpoint(int x, int y, bool control_card, int control_index){
	for (int i = 51; i >= 0; i--){
		int y_offset = (control_card && i == control_index) ? 36 : 0;
		int left = cardx(i);
		int right = left + 106;
		int top = 217 + y_offset;
		int bottom = 383 + y_offset;
		
		if (x >= left && x <= right && y >= top && y <= bottom){
			return i;
		}
	}
	
	return - 1;
}

int insertspaceatx(int x){
	int step = CARD_STEP + 1;
	int insert_index = (x - CARD_X0 + step / 2) / step;

	if (insert_index < 0) {
		insert_index = 0;
	}
	if (insert_index > 52) {
		insert_index = 52;
	}

	return insert_index;
}

void flipcard(Card_Deck& deck){
	if (!in_selection_range()) {
		return;
	}
	flipCardFace(deck, pos - 1);
};

int confirmcardposition(int l_index, int i_index){
	int final_index = i_index;

	if (final_index > l_index) {
		final_index--;
	}
	if (final_index < 0) {
		final_index = 0;
	}
	if (final_index > 51) {
		final_index = 51;
	}

	return final_index + 1;
}

void presentframe(int& page) {
    setvisualpage(page);
    page = 1 - page;
    setactivepage(page);
}

int main(){
	Card_Deck deck_52 = createStandardDeck();
	initwindow(1324, 668, "Card Deck Simulator");
	
	int page = 0;
	setbkcolor(GREEN);
	setactivepage(0);
	cleardevice();
	setactivepage(1);
	cleardevice();
	setactivepage(page);
	setvisualpage(page);

	bool frame = true;
	bool card_selected = false;
	int move_from_index = 0;
	int i_index = 1;
	
	while (program == 1){
		Mouse mouse = initmouse();
		
		if(card_selected){
			int pointed_i_index = insertspaceatx(mouse.x);
			if (pointed_i_index != i_index) {
				i_index = pointed_i_index;
				frame = true;
				}
			}
		
		if (keyPressedOnce(VK_LBUTTON, left_mouse_latch)){
			int clicked_index = cardatpoint(mouse.x, mouse.y, card_selected, move_from_index);
			card_selected = false;

			if (clicked_index >= 0) {
				pos = clicked_index + 1;
			} else {
				pos = 0;
			}
			frame = true;
		}
		
		if (in_selection_range() && keyPressedOnce('F', f_latch)){
			flipcard(deck_52);
			frame = true;
		}

		if (in_selection_range() && keyPressedOnce(VK_SPACE, space_latch)){
			if (card_selected) {
				moveCard(deck_52, move_from_index, i_index);
				pos = confirmcardposition(move_from_index, i_index);
				card_selected = false;
			} else {
				card_selected = true;
				move_from_index = pos - 1;
				i_index = pos;
			}
			frame = true;
		}
		
		if (pos >= 53){
			pos = 1;
		}
		
		if (pos < 0){
			pos = 52;
		}

		if (i_index > 52){
			i_index = 0;
		}

		if (i_index < 0){
			i_index = 52;
		}
		
		if(frame){
			setbkcolor(GREEN);
			cleardevice();
			settextjustify(CENTER_TEXT, TOP_TEXT);
			if (card_selected){
				DrawDeckControlled(deck_52, move_from_index, i_index);
			} else {
				DrawDeck(deck_52, in_selection_range() ? pos - 1 : 1);
			}
			presentframe(page);
			frame = false;
		}
		delay(1);
	}
	cleardevice();
	return 0;
}
