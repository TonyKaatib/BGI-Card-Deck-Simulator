#pragma once

#ifndef CARD_HPP
#define CARD_HPP

#include <iostream>
#include <algorithm>
#include <vector>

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
	if (i_index < 0 ) i_index = 0;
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

#endif // !CARD_HPP