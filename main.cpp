#include "graphics.hpp"
#include "mouse.hpp"
#include <stdlib.h>
#include <stdio.h>
#include <conio.h>

static int program = 1;

static bool space_latch = true;
static bool right_latch = true;
static bool left_latch = true;
static bool f_latch = true;
static bool s_latch = true;
static bool r_latch = true;
static bool z_latch = true;
static bool x_latch = true;
static bool c_latch = true;
static bool q_latch = true;
static bool e_latch = true;
static bool left_mouse_latch = true;
static bool right_mouse_latch = true;

int cardx(int index){
	return CARD_X0 + (CARD_STEP + 1) * index;
}

int cardatpoint(int x, int y, bool control_card, int control_first, int control_last){
	for (int i = 51; i >= 0; i--){
		int y_offset = (control_card && i >= control_first && i <= control_last) ? -36 : 0;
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

void flipcard(Card_Deck& deck, int s_index, int l_index){
	if (!in_selection_range()) {
		return;
	}
	for (int i = s_index; i <= l_index; i++) {
		flipCardFace(deck, i);
	}
};

/*int confirmcardposition(int l_index, int i_index){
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
}*/

void setselection(int s_index, int l_index, int& selected_first, int& selected_last){
	if (s_index > l_index) {
		int temp = s_index;
		s_index = l_index;
		l_index = temp;
	}
	if (s_index < 0) {
		s_index = 0;
	}
	if (l_index > 51) {
		l_index = 51;
	}
	selected_first = s_index;
	selected_last = l_index;
	pos = selected_first + 1;
}

void insertselection(Card_Deck& deck, int move_first, int move_last, int i_index, int& selected_first, int& selected_last){
	int count = move_last - move_first + 1;
	int new_first = moveCardRange(deck, move_first, move_last, i_index);
	setselection(new_first, new_first + count - 1, selected_first, selected_last);
}

void moveselectionleft(Card_Deck& deck, int& selected_first, int& selected_last){
	if (selected_first <= 0) {
		return;
	}
	insertselection(deck, selected_first, selected_last, selected_first - 1, selected_first, selected_last);
}

void moveselectionright(Card_Deck& deck, int& selected_first, int& selected_last){
	if (selected_last >= 51) {
		return;
	}
	insertselection(deck, selected_first, selected_last, selected_last + 2, selected_first, selected_last);
}

void presentframe(int& page) {
    setvisualpage(page);
    page = 1 - page;
    setactivepage(page);
}

int main(){
	Card_Deck deck_52 = createStandardDeck();
	srand((unsigned int)time(NULL));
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
	int move_last_index = 0;
	int selected_first = 0;
	int selected_last = 0;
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
			int clicked_index = cardatpoint(mouse.x, mouse.y, card_selected, move_from_index, move_last_index);
			card_selected = false;

			if (clicked_index >= 0) {
				if (KEYDOWN(VK_LSHIFT) && in_selection_range()) {
					setselection(pos - 1, clicked_index, selected_first, selected_last);
				} else {
					setselection(clicked_index, clicked_index, selected_first, selected_last);
				}
			} else {
				pos = 0;
				selected_first = 0;
				selected_last = 0;
			}
			frame = true;
		}
		
		if (keyPressedOnce(VK_RBUTTON, right_mouse_latch)){
			if (card_selected) {
				insertselection(deck_52, move_from_index, move_last_index, i_index, selected_first, selected_last);
				card_selected = false;
			} else if (in_selection_range()) {
				card_selected = true;
				move_from_index = selected_first;
				move_last_index = selected_last;
				i_index = insertspaceatx(mouse.x);
			}

			frame = true;
		}
		
		if (in_selection_range() && keyPressedOnce('F', f_latch)){
			flipcard(deck_52, selected_first, selected_last);
			frame = true;
		}

		if (keyPressedOnce('S', s_latch)){
			random_shuffle(deck_52.begin(), deck_52.end());
			pos = 0;
			card_selected = false;
			frame = true;
		}

		if (keyPressedOnce('R', r_latch)){
			deck_52 = createStandardDeck();
			pos = 0;
			selected_first = 0;
			selected_last = 0;
			card_selected = false;
			frame = true;
		}
		
		if (keyPressedOnce('Z', z_latch)){
			riffleShuffleDeck(deck_52, true);
			pos = 0;
			selected_first = 0;
			selected_last = 0;
			card_selected = false;
			frame = true;
		}

		if (keyPressedOnce('X', x_latch)){
			riffleShuffleDeck(deck_52, false);
			pos = 0;
			selected_first = 0;
			selected_last = 0;
			card_selected = false;
			frame = true;
		}

		if (keyPressedOnce('C', c_latch)){
			riffleShuffleDeck(deck_52, rand() % 2 == 0);
			pos = 0;
			selected_first = 0;
			selected_last = 0;
			card_selected = false;
			frame = true;
		}
		
		if (in_selection_range() && keyPressedOnce('Q', q_latch)){
			if (card_selected) {
				i_index--;
			} else {
				moveselectionleft(deck_52, selected_first, selected_last);
			}
			frame = true;
		}

		if (in_selection_range() && keyPressedOnce('E', e_latch)){
			if (card_selected) {
				i_index++;
			} else {
				moveselectionright(deck_52, selected_first, selected_last);
			}
			frame = true;
		}
		
		if (in_selection_range() && keyPressedOnce(VK_SPACE, space_latch)){
			if (card_selected) {
				insertselection(deck_52, move_from_index, move_last_index, i_index, selected_first, selected_last);
				card_selected = false;
			} else {
				card_selected = true;
				move_from_index = selected_first;
				move_last_index = selected_last;
				i_index = selected_first;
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
				DrawDeckControlled(deck_52, move_from_index, move_last_index, i_index);
			} else if (in_selection_range()) {
				DrawDeck(deck_52, selected_first, selected_last);
			} else {
				DrawDeck(deck_52);
			}
			displayselection(card_selected, i_index, selected_first, selected_last);
			//
			displayinfo(card_selected, i_index, selected_first, selected_last);
			displaykeycontrol1();
			displaykeycontrol2();
			displaymousecontrol();
			displaycardname(deck_52, selected_first, selected_last);
			presentframe(page);
			frame = false;
		}
		delay(1);
	}
	cleardevice();
	return 0;
}
