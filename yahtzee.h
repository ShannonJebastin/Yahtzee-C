/**
 * @file yahtzee.h
 * @brief Function declarations for the Yahtzee program.
 * @author Shannon Jebastin
 */

#ifndef YAHTZEE_H
#define YAHTZEE_H

/**
 * @brief Structure to hold a Yahtzee scorecard.
 *
 * Each member represents a category in Yahtzee.
 * - Signed integer members are initialized to -1 to indicate "unused".
 * - Unsigned integer members track totals and subtotals.
 */
typedef struct {
    int aces;                       /**< Score for Aces category (-1 if unused) */
    int twos;                       /**< Score for Twos category (-1 if unused) */
    int threes;                     /**< Score for Threes category (-1 if unused) */
    int fours;                      /**< Score for Fours category (-1 if unused) */
    int fives;                      /**< Score for Fives category (-1 if unused) */
    int sixes;                      /**< Score for Sixes category (-1 if unused) */
    unsigned int upper_subtotal;    /**< Sum of upper section scores */
    unsigned int upper_bonus;       /**< Upper section bonus (if applicable) */
    int three_of_a_kind;            /**< Score for Three of a Kind (-1 if unused) */
    int four_of_a_kind;             /**< Score for Four of a Kind (-1 if unused) */
    int full_house;                 /**< Score for Full House (-1 if unused) */
    int small_straight;             /**< Score for Small Straight (-1 if unused) */
    int large_straight;             /**< Score for Large Straight (-1 if unused) */
    int yahtzee;                    /**< Score for Yahtzee (-1 if unused) */
    int chance;                     /**< Score for Chance (-1 if unused) */
    unsigned int upper_total;       /**< Upper section total (subtotal + bonus) */
    unsigned int lower_total;       /**< Lower section total */
    unsigned int grand_total;       /**< Grand total of the scorecard */
} scorecard_type;


/**
 * @brief Prints out the values of the dice.
 * @param dice An array of 5 dice values.
 */
void display_dice(const unsigned int* dice);

/**
 * @brief Displays the game title, rules, and a greeting message.
 * This function prints a formatted title screen for the Yahtzee game.
 * It includes a header, a list of basic rules, and a personalized greeting message. The output is purely visual.
 */
void display_title();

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

/**
 * @brief Initializes all fields of a scorecard structure.
 * @param scorecard a pointer to a scorecard_type structure that will be initialized.
 */
void init_scorecard(scorecard_type* scorecard);

/**
 * @brief Displays the player's scorecard in a formatted layout.
 * @param scorecard a pointer to the current scorecard containing score values.
 */
void display_scorecard(const scorecard_type* scorecard);

/**
 * @brief Prompts the user to choose a scoring category that hasn't been used yet.
 * @param scorecard a pointer to the player's scorecard.
 * @return the validated choice that represents the scoring category.
 */
char get_scorecard_choice(const scorecard_type* scorecard);

/**
 * @brief Updates the scorecard based on the user's chosen scoring category.
 * @param scorecard a pointer to the scorecard_type structure being updated.
 * @param scorecard_choice a character representing the category the player selected (e.g., '1', 'T', 'Y').
 * @param dice pointer to an array of 5 dice values.
 */
void update_scorecard(scorecard_type* scorecard, char scorecard_choice, unsigned int* dice);

/**
 * @brief Determines whether all scorecard categories have been used.
 * @param scorecard a pointer to the scorecard_type structure containing category values.
 * @return true if every category has been used (no category equals -1), false otherwise.
 */
bool scorecard_is_full(const scorecard_type* scorecard);

/**
 * @brief Sorts an array of dice values in ascending order using selection sort.
 * @param dice Pointer to an array of NUM_DICE unsigned integers to be sorted.
 */
void sort_dice(unsigned int* dice);

/**
 * @brief Calculates the score for a specific upper section category.
 * @param dice Pointer to a constant array of NUM_DICE unsigned integers.
 * @param value The dice value to score (1-6).
 * @return The total score (count of matching dice * value), or 0 if no matches.
 */
int score_upper_value(const unsigned int* dice, unsigned int value);

/**
 * @brief Calculates the score for three of a kind.
 * @param dice Pointer to a constant array of NUM_DICE unsigned integers.
 * @return The sum of all dice if three of a kind exists, otherwise 0.
 */
int score_three_of_a_kind(const unsigned int* dice);

/**
 * @brief Calculates the score for four of a kind.
 * @param dice Pointer to a constant array of NUM_DICE unsigned integers.
 * @return The sum of all dice if four of a kind exists, otherwise 0.
 */
int score_four_of_a_kind(const unsigned int* dice);

/**
 * @brief Calculates the score for a full house.
 * @param dice Pointer to a constant array of NUM_DICE unsigned integers.
 * @return 25 if a full house pattern exists, otherwise 0.
 */
int score_full_house(const unsigned int* dice);

/**
 * @brief Calculates the score for a small straight.
 * @param dice Pointer to a constant array of NUM_DICE unsigned integers.
 * @return 30 if a small straight exists, otherwise 0.
 */
int score_small_straight(const unsigned int* dice);

/**
 * @brief Calculates the score for a large straight.
 * @param dice Pointer to a constant array of NUM_DICE unsigned integers.
 * @return 40 if a large straight exists, otherwise 0.
 */
int score_large_straight(const unsigned int* dice);

/**
 * @brief Calculates the score for a Yahtzee.
 * @param dice Pointer to a constant array of NUM_DICE unsigned integers.
 * @return 50 if all dice match (Yahtzee), otherwise 0.
 */
int score_yahtzee(const unsigned int* dice);

/**
 * @brief Calculates the score for the chance category.
 * @param dice Pointer to a constant array of NUM_DICE unsigned integers.
 * @return Sum of all the dice values.
 */
int score_chance(const unsigned int* dice);

#endif
