/**
 * @file yahtzee.c
 * @brief Implementation of Yahtzee dice rolling functions and main program.
 * @author Shannon Jebastin
 */

#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include <stdio.h>
#include <ctype.h>
#include <string.h>

#include "yahtzee.h"

/**
 * @brief Number of dice used in the Yahtzee game.
 */
#define NUM_DICE 5

/**
 * @brief Main entry point for the Yahtzee program.
 * @return int The exit status code.
 */
int main() {
    unsigned int dice[NUM_DICE];
    scorecard_type scorecard;
    char scorecard_choice;

    srand(time(NULL));
    init_scorecard(&scorecard);
    display_title();

    display_scorecard(&scorecard);
    // to play 13 rounds
    while (!scorecard_is_full(&scorecard)) {
        // roll the dice
        roll_dice(dice);
        // get the user's scoring choice
        scorecard_choice = get_scorecard_choice(&scorecard);
        // update the scorecard
        update_scorecard(&scorecard, scorecard_choice, dice);
        // display the scorecard
        display_scorecard(&scorecard);
    }
}

void display_title() {
    printf("\n");
    printf("╔═══════════════════════════════════════════════════════════════╗\n");
    printf("║                                                               ║\n");
    printf("║   ██    ██  █████  ██   ██ ████████ ███████ ███████ ███████   ║\n");
    printf("║    ██  ██  ██   ██ ██   ██    ██       ███  ██      ██        ║\n");
    printf("║     ████   ███████ ███████    ██      ███   █████   █████     ║\n");
    printf("║      ██    ██   ██ ██   ██    ██     ███    ██      ██        ║\n");
    printf("║      ██    ██   ██ ██   ██    ██    ███████ ███████ ███████   ║\n");
    printf("║                                                               ║\n");
    printf("╚═══════════════════════════════════════════════════════════════╝\n\n");
    printf("Thank you for this semester!\n\n");
}
void display_dice(const unsigned int* dice) {
    // [
    printf("\nYou rolled [");
    for (size_t i = 0; i < NUM_DICE; i++){
        // print the value at that index
        printf("%u", dice[i]);

        // for i = 4 don't print ',' after
        if (i < NUM_DICE - 1){
            printf(", ");
        }
    }
    // ]
    printf("]\n");
}

bool get_roll_again_choice() {
    // ask the user if they want to stop rolling ,s, r to roll again
    char input_buffer[255];

    //to check if the user give a valid input
    bool valid_choice = false;

    // roll again? yes or no
    bool roll_again = false;

    while (!valid_choice) {
        printf("\nEnter your choice (R to roll again, S to stop rolling): ");

        fgets(input_buffer, 255, stdin);
        char choice = toupper(input_buffer[0]);

        // if the length is 2 (one character plus newline)
        if (strlen(input_buffer) == 2) {
            if (choice == 'R') {
                // yes the user wants to roll again
                roll_again = true;
                // its a valid choice
                valid_choice = true;
            }
            else if (choice == 'S') {
                // no the user does not want to roll again
                roll_again = false;
                // its a valid choice
                valid_choice = true;
            }
            else {
                // if the choice is neither R or S--> invalid choice
                printf("Invalid choice! Try again.\n");
            }
        }

        // if the length is not 2 then its an invalid choice
        // - because that means the user typed something like 123r or r123?
        else {
            printf("Invalid choice! Try again.\n");
        }
    }

    return roll_again;
}

void get_roll_again_selections(const unsigned int* dice, bool* selections) {
    // for loop to set the all the values in the selections array to false
    // set selections[i] = false
    for (size_t i = 0; i < NUM_DICE; i++){
        selections[i] = false;
    }

    // valid- to check if the user did enter a valid choice
    bool valid = false;

    char buffer[255];

    // display the value of the dice along with the letters
    printf("\nLetter  A   B   C   D   E\n");
    printf("Value   ");
    for (size_t i = 0; i < NUM_DICE; i++) {
        printf("%u   ", dice[i]);
    }
    printf("\n");

    // enter the while loop- keep asking until the choice the user puts is true
        // if true
            // return true
    while (!valid) {
        // prompt the user to enter letters
        printf("\nEnter the letter(s) of the dice to roll again (A, B, C, D, E): ");
        fgets(buffer, 255, stdin);

        // assume valid unless proven otherwise
        valid = true;

        // check each character typed
        for (size_t i = 0; i < strlen(buffer); i++) {
            char letter = toupper(buffer[i]);
            if (letter == 'A') {
                selections[0] = true;
            }
            else if (letter == 'B') {
                selections[1] = true;
            }
            else if (letter == 'C') {
                selections[2] = true;
            }
            else if (letter == 'D') {
                selections[3] = true;
            }
            else if (letter == 'E') {
                selections[4] = true;
            }
            // to ignore the \n
            else if (letter == '\n') {
                // ignore...?
            }
            else {
                valid = false;
            }
        }

        if (!valid) {
            printf("Invalid selection! Try again.\n");
        }
    }
}

void roll_one_die(unsigned int* dice, size_t index) {
    // only roll the one die
    dice[index]  = rand() % 6 + 1;
}

void roll_selected_dice(unsigned int* dice, const bool* selections) {
    // loop over every index in the array of 5 boolean values
    for (size_t i = 0; i < NUM_DICE; i++) {
        // if at any index, the values is true
        if (selections[i] == true) {
            // send over the index to the roll_one_die function
            roll_one_die(dice, i);
        }
    }
}

void roll_dice(unsigned int* dice) {
    bool selections[NUM_DICE];
    // roll again from the get_roll_again_choice function
    bool roll_again;
    // roll all dice
    for (size_t i = 0; i < NUM_DICE; i++) {
        dice[i] = rand() % 6 + 1;
    }

    // then display the dice values (using the display_dice method)
    display_dice(dice);

    // up to 2 more rolls
    for (size_t round = 2; round < 4; round++) {
        roll_again = get_roll_again_choice();
        if (!roll_again) {
            return;
        }

        // If they would like to roll again, the method should prompt the user to make their selections of
        // which dice to roll again (using the get_roll_again_selections method)
        get_roll_again_selections(dice, selections);

        //  then roll those dice again (using the roll_selected_dice method).
        // The method should allow up to three rounds of rolling the dice,
        // and also allow stopping after the first or second roll.
        roll_selected_dice(dice, selections);

        // display the dice values
        display_dice(dice);
    }
}

// init_scorecard accepts a pointer to a scorecard structure, and initializes the scorecard.
void init_scorecard(scorecard_type* scorecard) {
    //The signed integer members should all be initialized to -1 (to indicate "unused");
    scorecard->aces = -1;
    scorecard->twos = -1;
    scorecard->threes = -1;
    scorecard->fours = -1;
    scorecard->fives = -1;
    scorecard->sixes = -1;
    scorecard->three_of_a_kind = -1;
    scorecard->four_of_a_kind = -1;
    scorecard->full_house = -1;
    scorecard->small_straight = -1;
    scorecard->large_straight = -1;
    scorecard->yahtzee = -1;
    scorecard->chance = -1;

    // the unsigned integer members should all be initialized to zero.
    scorecard->upper_subtotal = 0;
    scorecard->upper_bonus = 0;
    scorecard->upper_total = 0;
    scorecard->lower_total = 0;
    scorecard->grand_total = 0;
}

// display_scorecard accepts a pointer to a scorecard structure (that it cannot modify),
// and prints the scorecard (including actual score values) to standard output.
void display_scorecard(const scorecard_type* scorecard) {
    //printf("%c    %-16s $4d\n", '2', "TWOS", 4);
    printf("\n");
    printf("╔══════════════════════════════╗\n");
    printf("║          SCORECARD           ║\n");
    printf("╚══════════════════════════════╝\n");
    // upper section
    // Show menu key '1', label, and a '-' for no score
    // Check if Aces is unfilled (-1 means unassigned)
    if (scorecard->aces == -1) {
        printf("%c    %-16s -\n", '1', "Aces");
    }
    // Print aligned label and the stored score
    else {
        printf("     %-13s %4d\n", "Aces", scorecard->aces);
    }

    if (scorecard->twos == -1) {
        printf("%c    %-16s -\n", '2', "Twos");
    }
    else {
        printf("     %-13s %4d\n", "Twos", scorecard->twos);
    }

    if (scorecard->threes == -1) {
        printf("%c    %-16s -\n", '3', "Threes");
    }
    else {
        printf("     %-13s %4d\n", "Threes", scorecard->threes);
    }

    if (scorecard->fours == -1) {
        printf("%c    %-16s -\n", '4', "Fours");
    }
    else {
        printf("     %-13s %4d\n", "Fours", scorecard->fours);
    }

    if (scorecard->fives == -1) {
        printf("%c    %-16s -\n", '5', "Fives");
    }
    else {
        printf("     %-13s %4d\n", "Fives", scorecard->fives);
    }

    if (scorecard->sixes == -1) {
        printf("%c    %-16s -\n", '6', "Sixes");
    }
    else {
        printf("     %-13s %4d\n", "Sixes", scorecard->sixes);
    }

    printf("---------------------------------\n");
    printf("     %-13s %4u\n", "Subtotal", scorecard->upper_subtotal);
    printf("     %-13s %4u\n", "Bonus", scorecard->upper_bonus);
    printf("---------------------------------\n");

    // lower section
    if (scorecard->three_of_a_kind == -1) {
        printf("%c    %-16s -\n", 'T', "3 of a kind");
    }
    else {
        printf("     %-13s %4d\n", "3 of a kind", scorecard->three_of_a_kind);
    }

    if (scorecard->four_of_a_kind == -1) {
        printf("%c    %-16s -\n", 'F', "4 of a kind");
    }
    else {
        printf("     %-13s %4d\n", "4 of a kind", scorecard->four_of_a_kind);
    }

    if (scorecard->full_house == -1) {
        printf("%c    %-16s -\n", 'H', "Full house");
    }
    else {
        printf("     %-13s %4d\n", "Full house", scorecard->full_house);
    }

    if (scorecard->small_straight == -1) {
        printf("%c    %-16s -\n", 'S', "Small straight");
    }
    else {
        printf("     %-13s %4d\n", "Small straight", scorecard->small_straight);
    }

    if (scorecard->large_straight == -1) {
        printf("%c    %-16s -\n", 'L', "Large straight");
    }
    else {
        printf("     %-13s %4d\n", "Large straight", scorecard->large_straight);
    }

    if (scorecard->yahtzee == -1) {
        printf("%c    %-16s -\n", 'Y', "Yahtzee");
    }
    else {
        printf("     %-13s %4d\n", "Yahtzee", scorecard->yahtzee);
    }

    if (scorecard->chance == -1) {
        printf("%c    %-16s -\n", 'C', "Chance");
    }
    else {
        printf("     %-13s %4d\n", "Chance", scorecard->chance);
    }

    printf("---------------------------------\n");
    printf("---------------------------------\n");
    printf("     %-13s %4u\n", "Upper total", scorecard->upper_total);
    printf("     %-13s %4u\n", "Lower total", scorecard->lower_total);
    printf("     %-13s %4u\n", "Grand total", scorecard->grand_total);
    printf("\n");
}

// get_scorecard_choice accepts a pointer to a scorecard structure,
// uses it to determine which scorecard choices are not yet used (i.e., still have a value of -1), and
// then prompts the user to enter a still-possible scoring choice.
// If the user enters an invalid choice (whether it is a bogus character/string,
// or simply an already-used category), the function should prompt the user to try again.
// The method should ultimately return the character corresponding to the scorecard choice (e.g., '2' for "twos",
// 'S' for "small straight").
char get_scorecard_choice(const scorecard_type* scorecard) {
    char input_buffer[255];
    bool valid_choice = false;
    char choice;

    // Loop until the user enters a valid, unused category.
    while (!valid_choice) {
        // print the prompt with available choices
        printf("\nEnter your scoring category (");

        // print each available choice
        // Helper to format commas between category options
        bool first = true;

        if (scorecard->aces == -1) {
            // Aces unused?
            // Print comma if not first item
            if (!first) printf(", ");
            // Display category key.
            printf("1");
            // Mark that first item has been printed
            first = false;
        }
        if (scorecard->twos == -1) {
            if (!first) printf(", ");
            printf("2");
            first = false;
        }
        if (scorecard->threes == -1) {
            if (!first) printf(", ");
            printf("3");
            first = false;
        }
        if (scorecard->fours == -1) {
            if (!first) printf(", ");
            printf("4");
            first = false;
        }
        if (scorecard->fives == -1) {
            if (!first) printf(", ");
            printf("5");
            first = false;
        }
        if (scorecard->sixes == -1) {
            if (!first) printf(", ");
            printf("6");
            first = false;
        }
        if (scorecard->three_of_a_kind == -1) {
            if (!first) printf(", ");
            printf("T");
            first = false;
        }
        if (scorecard->four_of_a_kind == -1) {
            if (!first) printf(", ");
            printf("F");
            first = false;
        }
        if (scorecard->full_house == -1) {
            if (!first) printf(", ");
            printf("H");
            first = false;
        }
        if (scorecard->small_straight == -1) {
            if (!first) printf(", ");
            printf("S");
            first = false;
        }
        if (scorecard->large_straight == -1) {
            if (!first) printf(", ");
            printf("L");
            first = false;
        }
        if (scorecard->yahtzee == -1) {
            if (!first) printf(", ");
            printf("Y");
            first = false;
        }
        if (scorecard->chance == -1) {
            if (!first) printf(", ");
            printf("C");
            first = false;
        }

        // Close the list and add input colon
        printf("): ");

        fgets(input_buffer, 255, stdin);
        choice = toupper(input_buffer[0]);

        // if the length is 2 (one character plus newline)
        if (strlen(input_buffer) == 2) {
            // check if the choice is valid and unused
            if (choice == '1' && scorecard->aces == -1) {
                valid_choice = true;
            }
            else if (choice == '2' && scorecard->twos == -1) {
                valid_choice = true;
            }
            else if (choice == '3' && scorecard->threes == -1) {
                valid_choice = true;
            }
            else if (choice == '4' && scorecard->fours == -1) {
                valid_choice = true;
            }
            else if (choice == '5' && scorecard->fives == -1) {
                valid_choice = true;
            }
            else if (choice == '6' && scorecard->sixes == -1) {
                valid_choice = true;
            }
            else if (choice == 'T' && scorecard->three_of_a_kind == -1) {
                valid_choice = true;
            }
            else if (choice == 'F' && scorecard->four_of_a_kind == -1) {
                valid_choice = true;
            }
            else if (choice == 'H' && scorecard->full_house == -1) {
                valid_choice = true;
            }
            else if (choice == 'S' && scorecard->small_straight == -1) {
                valid_choice = true;
            }
            else if (choice == 'L' && scorecard->large_straight == -1) {
                valid_choice = true;
            }
            else if (choice == 'Y' && scorecard->yahtzee == -1) {
                valid_choice = true;
            }
            else if (choice == 'C' && scorecard->chance == -1) {
                valid_choice = true;
            }
            else {
                printf("Invalid choice!  Please try again.\n");
            }
        }
        else {
            printf("Invalid choice!  Please try again.\n");
        }
    }

    return choice;
}

void update_scorecard(scorecard_type* scorecard, char scorecard_choice, unsigned int* dice) {
    // score the user-indicated line with a value of +1
    // If user chose Aces
    if (scorecard_choice == '1') {
        // Assign score of 1
        scorecard->aces = score_upper_value(dice, 1);
    }
    else if (scorecard_choice == '2') {
        scorecard->twos = score_upper_value(dice, 2);
    }
    else if (scorecard_choice == '3') {
        scorecard->threes = score_upper_value(dice, 3);
    }
    else if (scorecard_choice == '4') {
        scorecard->fours = score_upper_value(dice, 4);
    }
    else if (scorecard_choice == '5') {
        scorecard->fives = score_upper_value(dice, 5);
    }
    else if (scorecard_choice == '6') {
        scorecard->sixes = score_upper_value(dice, 6);
    }
    else if (scorecard_choice == 'T') {
        scorecard->three_of_a_kind = score_three_of_a_kind(dice);
    }
    else if (scorecard_choice == 'F') {
        scorecard->four_of_a_kind = score_four_of_a_kind(dice);
    }
    else if (scorecard_choice == 'H') {
        scorecard->full_house = score_full_house(dice);
    }
    else if (scorecard_choice == 'S') {
        scorecard->small_straight = score_small_straight(dice);
    }
    else if (scorecard_choice == 'L') {
        scorecard->large_straight = score_large_straight(dice);
    }
    else if (scorecard_choice == 'Y') {
        scorecard->yahtzee = score_yahtzee(dice);
    }
    else if (scorecard_choice == 'C') {
        scorecard->chance = score_chance(dice);
    }

    // compute upper subtotal
    scorecard->upper_subtotal = 0;
    if (scorecard->aces != -1) {
        scorecard->upper_subtotal += scorecard->aces;
    }
    if (scorecard->twos != -1) {
        scorecard->upper_subtotal += scorecard->twos;
    }
    if (scorecard->threes != -1) {
        scorecard->upper_subtotal += scorecard->threes;
    }
    if (scorecard->fours != -1) {
        scorecard->upper_subtotal += scorecard->fours;
    }
    if (scorecard->fives != -1) {
        scorecard->upper_subtotal += scorecard->fives;
    }
    if (scorecard->sixes != -1) {
        scorecard->upper_subtotal += scorecard->sixes;
    }

    // compute upper bonus (35 points if subtotal >= 63)
    if (scorecard->upper_subtotal >= 63) {
        scorecard->upper_bonus = 35;
    }
    else {
        scorecard->upper_bonus = 0;
    }

    // compute upper total (subtotal + bonus)
    scorecard->upper_total = scorecard->upper_subtotal + scorecard->upper_bonus;

    // compute lower subtotal
    // Reset lower total before summing
    scorecard->lower_total = 0;
    if (scorecard->three_of_a_kind != -1) {
        scorecard->lower_total += scorecard->three_of_a_kind;
    }
    if (scorecard->four_of_a_kind != -1) {
        scorecard->lower_total += scorecard->four_of_a_kind;
    }
    if (scorecard->full_house != -1) {
        scorecard->lower_total += scorecard->full_house;
    }
    if (scorecard->small_straight != -1) {
        scorecard->lower_total += scorecard->small_straight;
    }
    if (scorecard->large_straight != -1) {
        scorecard->lower_total += scorecard->large_straight;
    }
    if (scorecard->yahtzee != -1) {
        scorecard->lower_total += scorecard->yahtzee;
    }
    if (scorecard->chance != -1) {
        scorecard->lower_total += scorecard->chance;
    }

    // compute grand total
    scorecard->grand_total = scorecard->upper_total + scorecard->lower_total;
}

bool scorecard_is_full(const scorecard_type* scorecard) {
    // check if all categories are used (not equal to -1)
    if (scorecard->aces != -1 &&
        scorecard->twos != -1 &&
        scorecard->threes != -1 &&
        scorecard->fours != -1 &&
        scorecard->fives != -1 &&
        scorecard->sixes != -1 &&
        scorecard->three_of_a_kind != -1 &&
        scorecard->four_of_a_kind != -1 &&
        scorecard->full_house != -1 &&
        scorecard->small_straight != -1 &&
        scorecard->large_straight != -1 &&
        scorecard->yahtzee != -1 &&
        scorecard->chance != -1) {
            return true;
        }

    return false;
}

void sort_dice(unsigned int* dice){
    for (size_t i = 0; i < NUM_DICE - 1; i++) {
        size_t min_index = i;
        for (size_t j = i + 1; j < NUM_DICE; j++) {
            if (dice[j] < dice[min_index]) {
                min_index = j;
            }
        }
        if (min_index != i) {
            unsigned int temp = dice[i];
            dice[i] = dice[min_index];
            dice[min_index] = temp;
        }

    }
}

int score_upper_value(const unsigned int* dice, unsigned int value) {
    unsigned int count = 0;
    for (size_t i = 0; i < NUM_DICE; i++) {
        if (dice[i] == value) {
            count++;
        }
    }
    return count * value;
}

int score_three_of_a_kind(const unsigned int* dice) {
    // maybe create a copy of the dice to sort
    // don't forget to use NUM_DICE instead of 5
    unsigned int sorted_dice[NUM_DICE];
    // for statement to fill the dice
    for (size_t i = 0; i < NUM_DICE; i++) {
        sorted_dice[i] = dice[i];
    }

    // now sort the copied dice
    sort_dice(sorted_dice);

    // check if there are three in a row that are the same value
    // check index 0,1,2
    if (sorted_dice[0] == sorted_dice[1] && sorted_dice[1] == sorted_dice[2]) {
        int sum = 0;
        for (size_t i = 0; i < NUM_DICE; i++) {
            sum += sorted_dice[i];
        }
        return sum;
    }

    // check index 1,2,3
    else if (sorted_dice[1] == sorted_dice[2] && sorted_dice[2] == sorted_dice[3]) {
        int sum = 0;
        for (size_t i = 0; i < NUM_DICE; i++) {
            sum += sorted_dice[i];
        }
        return sum;
    }

    // check index 2,3,4
    else if (sorted_dice[2] == sorted_dice[3] && sorted_dice[3] == sorted_dice[4]) {
        int sum = 0;
        for (size_t i = 0; i < NUM_DICE; i++) {
            sum += sorted_dice[i];
        }
        return sum;
    }
    // if none found
    return 0;
}

int score_four_of_a_kind(const unsigned int* dice) {
    // create a copy of the dice  to sort
    unsigned int sorted_dice[NUM_DICE];
    for (size_t i = 0; i < NUM_DICE; i++) {
        sorted_dice[i] = dice[i];
    }

    // sort the copied dice array
    sort_dice(sorted_dice);

    // check if there are four in a row that are the same
    // check positions 0, 1, 2, 3
    if (sorted_dice[0] == sorted_dice[1] &&
        sorted_dice[1] == sorted_dice[2] &&
        sorted_dice[2] == sorted_dice[3]) {
        // sum all dice
        int sum = 0;
        for (size_t i = 0; i < NUM_DICE; i++) {
            sum += sorted_dice[i];
        }
        return sum;
        }
    // check positions 1, 2, 3, 4
    else if (sorted_dice[1] == sorted_dice[2] &&
             sorted_dice[2] == sorted_dice[3] &&
             sorted_dice[3] == sorted_dice[4]) {
        // sum all dice
        int sum = 0;
        for (size_t i = 0; i < NUM_DICE; i++) {
            sum += sorted_dice[i];
        }
        return sum;
             }

    // if no four of a kind found
    return 0;
}

int score_full_house(const unsigned int* dice) {
    // create a copy of the dice array to sort
    unsigned int sorted_dice[NUM_DICE];
    for (size_t i = 0; i < NUM_DICE; i++) {
        sorted_dice[i] = dice[i];
    }

    // sort the copied array
    sort_dice(sorted_dice);

    // full house is
    // pattern 1: AAA BB
    // pattern 2: AA BBB

    // so pattern 1: positions 0,1,2 are the same AND positions 3,4 are the same
    if (sorted_dice[0] == sorted_dice[1] &&
        sorted_dice[1] == sorted_dice[2] &&
        sorted_dice[3] == sorted_dice[4] &&
        sorted_dice[2] != sorted_dice[3]) {
        // score of 25? check
        return 25;
        }
    // so pattern 2: positions 0,1 are the same AND positions 2,3,4 are the same
    else if (sorted_dice[0] == sorted_dice[1] &&
             sorted_dice[2] == sorted_dice[3] &&
             sorted_dice[3] == sorted_dice[4] &&
             sorted_dice[1] != sorted_dice[2]) {
        return 25;
             }

    // no full house found
    return 0;
}

int score_small_straight(const unsigned int* dice) {
    // create a copy of the dice array to sort
    unsigned int sorted_dice[NUM_DICE];
    for (size_t i = 0; i < NUM_DICE; i++) {
        sorted_dice[i] = dice[i];
    }

    // sort the copied array
    sort_dice(sorted_dice);

    // small straight is 4 consecutive numbers
    // possible small straights: 1-2-3-4, 2-3-4-5, 3-4-5-6

    // check for consecutive runs of 4
    // we need to check if there are 4 consecutive different values

    // create array to track which values are present
    bool has_value[7] = {false}; // index 0 unused, 1-6 for dice values
    for (size_t i = 0; i < NUM_DICE; i++) {
        // change the value from false to true if this number is there
        // otherwise stays false
        has_value[sorted_dice[i]] = true;
    }

    // check for 1-2-3-4
    if (has_value[1] && has_value[2] && has_value[3] && has_value[4]) {
        return 30;
    }
    // check for 2-3-4-5
    if (has_value[2] && has_value[3] && has_value[4] && has_value[5]) {
        return 30;
    }
    // check for 3-4-5-6
    if (has_value[3] && has_value[4] && has_value[5] && has_value[6]) {
        return 30;
    }

    // no small straight found
    return 0;
}

int score_large_straight(const unsigned int* dice) {
    // create a copy of the dice array to sort
    unsigned int sorted_dice[NUM_DICE];
    for (size_t i = 0; i < NUM_DICE; i++) {
        sorted_dice[i] = dice[i];
    }

    // sort the copied array
    sort_dice(sorted_dice);

    // large straight is 5 consecutive numbers
    // possible large straights: 1-2-3-4-5 or 2-3-4-5-6

    // check for 1-2-3-4-5
    if (sorted_dice[0] == 1 &&
        sorted_dice[1] == 2 &&
        sorted_dice[2] == 3 &&
        sorted_dice[3] == 4 &&
        sorted_dice[4] == 5) {
        return 40;
        }
    // check for 2-3-4-5-6
    else if (sorted_dice[0] == 2 &&
             sorted_dice[1] == 3 &&
             sorted_dice[2] == 4 &&
             sorted_dice[3] == 5 &&
             sorted_dice[4] == 6) {
        return 40;
             }

    // no large straight found
    return 0;
}

int score_yahtzee(const unsigned int* dice) {
    // yahtzee is all 5 dice showing the same value
    // check if all dice are equal to the first die
    for (size_t i = 1; i < NUM_DICE; i++) {
        if (dice[i] != dice[0]) {
            // not a yahtzee
            return 0;
        }
    }

    // all dice are the same
    return 50;
}
int score_chance(const unsigned int* dice) {
    // chance is just the sum of all dice
    int sum = 0;
    for (size_t i = 0; i < NUM_DICE; i++) {
        sum += dice[i];
    }
    return sum;
}
