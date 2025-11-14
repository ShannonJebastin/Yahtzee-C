#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include "yahtzee.h"

#define NUM_DICE 5

int main() {
    unsigned int dice[NUM_DICE];

    srand(time(NULL));

    roll_dice(dice);
}

void display_dice(const unsigned int* dice) {
    // TODO
}

bool get_roll_again_choice() {
    // TODO
}

void get_roll_again_selections(const unsigned int* dice, bool* selections) {
    // TODO
}

void roll_one_die(unsigned int* dice, size_t index) {
    // TODO
}

void roll_selected_dice(unsigned int* dice, const bool* selections) {
    // TODO
}

void roll_dice(unsigned int* dice) {
    // TODO
}
