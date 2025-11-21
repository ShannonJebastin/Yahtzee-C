/**
 * @file yahtzee.h
 * @brief Function declarations for the Yahtzee program.
 * @author Shannon Jebastin
 */

#ifndef YAHTZEE_H
#define YAHTZEE_H

/**
 * @brief Prints out the values of the dice.
 * @param dice An array of 5 dice values.
 */
void display_dice(const unsigned int* dice);

/**
 * @brief prompts the user to ask if they'd like to roll again (R) or stop rolling (S).
 * @return true if the choice is to roll again (R)
 */
bool get_roll_again_choice();

/**
 * @brief display the dice values along with corresponding letters A–E,
 * and prompt the user to enter the letter(s) of the dice they'd like to roll again.
 * @param dice an array of 5 dice values
 * @param selections array of 5 boolean values
 */
void get_roll_again_selections(const unsigned int* dice, bool* selections);

/**
 * @brief rolls one die of a provided index and updates the corresponding value in the array
 * @param dice an array of 5 dice values
 * @param index index of the one die to roll again
 */
void roll_one_die(unsigned int* dice, size_t index);

/**
 * @brief For each of the dice, if the value in the boolean array is true, then roll the die again
 * to update the die's value in the array of dice values.
 * @param dice array of 5 dice values
 * @param selections array of 5 boolean values
 */
void roll_selected_dice(unsigned int* dice, const bool* selections);

/**
 * @brief rolling all 5 dice, then prompt the user
 * @param dice an array of 5 dice values
 */
void roll_dice(unsigned int* dice);

#endif
