#ifndef YAHTZEE_H
#define YAHTZEE_H

void display_dice(const unsigned int* dice);

bool get_roll_again_choice();

void get_roll_again_selections(const unsigned int* dice, bool* selections);

void roll_one_die(unsigned int* dice, size_t index);

void roll_selected_dice(unsigned int* dice, const bool* selections);

void roll_dice(unsigned int* dice);

#endif
