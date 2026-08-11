#pragma once

#ifndef CARD_HPP
#define CARD_HPP

#include <iostream>
#include <algorithm>
#include <vector>
#include <ctime>

using namespace std;

struct Card{
	int rank;
	int suit;
	bool face_up;
};

using Card_Deck = vector<Card>;

bool isRed(const Card& card) {
    return card.suit == 1 || card.suit == 2; 
}

int isRedSuit(int suit) {
    return suit == 1 || suit == 2;
}

string suitToString(int suit) {
    switch (suit) {
        case 1: return "H";
        case 2: return "D";
        case 3: return "S";
        case 4: return "C";
        default: return "?";
    }
}

string rankToString(int rank) {
    switch (rank) {
        case 1:  return "A";
        case 11: return "J";
        case 12: return "Q";
        case 13: return "K";
        default: return to_string(rank);
    }
}

string cardToString(const Card& card) {
    return rankToString(card.rank) + suitToString(card.suit);
}

Card_Deck createStandardDeck() {
    Card_Deck card_deck;
    card_deck.reserve(52);

    for (int suit = 1; suit <= 4; ++suit) {
        for (int rank = 1; rank <= 13; ++rank) {
            card_deck.push_back({rank, suit, true});
        }
    }
    return card_deck;
}

void setCardFace(vector<Card>& deck, int i, bool face_up){
	deck[i].face_up = face_up;
}

void flipCardFace(vector<Card>& deck, int i){
	deck[i].face_up = !deck[i].face_up;
}

void moveCard(vector<Card>& deck, int l_index, int i_index){
	if (l_index < 0 || l_index >= (int)deck.size()) return;
	if (i_index < 0) i_index = 0;
	if (i_index > (int)deck.size()){
		i_index = deck.size();
	}
	
	Card new_position = deck[l_index];
	deck.erase(deck.begin() + l_index);
	
	if (i_index > l_index){
		i_index--;
	} 
	
	deck.insert(deck.begin() + i_index, new_position);
}

int moveCardRange(vector<Card>& deck, int s_index, int l_index, int i_index){
	if (s_index < 0 || l_index >= (int)deck.size() || s_index > l_index){
		return s_index;
	}
	
	if (i_index < 0){
		i_index = 0;
	}
	
	if (i_index > (int)deck.size()){
		i_index = deck.size();
	}
	
	if (i_index >= s_index && i_index <= l_index + 1) {
		return s_index;
	}
	
	int range_size = l_index - s_index + 1;
	Card_Deck selection(deck.begin() + s_index, deck.begin() + l_index + 1);
	deck.erase(deck.begin() + s_index, deck.begin() + l_index + 1);
	
	if (i_index > l_index) {
		i_index -= range_size;
	}
	
	if (i_index < 0) {
		i_index = 0;
	}
	
	if (i_index > (int)deck.size()){
		i_index = deck.size();
	}
	
	deck.insert(deck.begin() + i_index, selection.begin(), selection.end());
	return i_index;
}

void shuffleDeck(vector<Card>& deck){
	static bool rand = false;
	
	if(!rand){
		srand((unsigned int)time(NULL));
		rand = true;
	}
	
	random_shuffle(deck.begin(), deck.end());
}

void riffleShuffleDeck(Card_Deck& deck, bool start_left){
	int half = deck.size() / 2;
	Card_Deck shuffled;
	shuffled.reserve(deck.size());

	for (int i = 0; i < half; i++) {
		if (start_left) {
			shuffled.push_back(deck[i]);
			shuffled.push_back(deck[i + half]);
		} else {
			shuffled.push_back(deck[i + half]);
			shuffled.push_back(deck[i]);
		}
	}

	deck = shuffled;
}
#endif // !CARD_HPP