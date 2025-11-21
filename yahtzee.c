/**
 * @file yahtzee.c
 * @brief Implementation of Yahtzee dice rolling functions and main program.
 * @author Shannon Jebastin
 */

#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include "yahtzee.h"
#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define NUM_DICE 5

/**
 * @brief Main entry point for the Yahtzee program.
 * @return int The exit status code.
 */
int main() {
    unsigned int dice[NUM_DICE];

    srand(time(NULL));

    roll_dice(dice);
}

void display_dice(const unsigned int* dice) {
    // [
    printf("\nYou rolled [");
    for (size_t i = 0; i < NUM_DICE; i++){
        // print the value at that index
        printf("%u",dice[i]);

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