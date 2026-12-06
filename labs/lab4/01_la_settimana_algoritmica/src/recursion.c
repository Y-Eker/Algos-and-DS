#include "recursion.h"
#include <ctype.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

void normalize_text(char *text, char *result) {
    int result_index = 0;
    for (int i = 0; i < strlen(text); i++) {
        if (isalpha(text[i])) {
            result[result_index++] = tolower(text[i]);
        }
    }
    result[result_index] = '\0';
}



PalindromeResult check_palindrome(char *text, int step) {
    if (strlen(text) == 0) return PALINDROME_INVALID_TEXT;
    if (strlen(text) == 1 || text[0] != text[strlen(text) - 1]) return PALINDROME_NOT_FOUND;
    if (strlen(text) / 2 == step) return PALINDROME_FOUND;
    if (text[step] != text[strlen(text) - 1 - step]) return PALINDROME_NOT_FOUND;


    return check_palindrome(text, step+1);
}

PalindromeResult recognize_palindrome(const char text[]) {
    /* normalize the text and perform the recursive check. */
    char *normalized = malloc((strlen(text) + 1) * sizeof(char));
    if (!normalized) return PALINDROME_ERROR;
    normalize_text(text, normalized);

    PalindromeResult Res = check_palindrome(normalized, 0);
    free(normalized);
    return Res;
}

void reverse(char *bits, int step) {
    for (int i = 0; i < step / 2; i++) {
        char t = bits[i];
        bits[i] = bits[step - 1 - i];
        bits[step - 1 - i] = t;
    }
}

void recursive_binary_converter(unsigned int decimal_number, char *binary_digits, int step) {
    if (decimal_number == 0) {
        reverse(binary_digits, step);
        binary_digits[step] = '\0';
        return;
    }
    binary_digits[step] = decimal_number % 2 + '0';
    recursive_binary_converter(decimal_number / 2, binary_digits, step + 1);
}

void generate_secret_code(unsigned int decimal_number, char binary_digits[]) {
    /* generate the binary digits recursively. */
    if (decimal_number == 0) {
        binary_digits[0] = '0';
        binary_digits[1] = '\0';
    }
    else {
        recursive_binary_converter(decimal_number, binary_digits, 0);
    }
}

int get_card_value(CardValue x, CardSuit y) {
    return (x - 2) * 4 + y;
}

void get_card_stats(int val, CardValue *x, CardSuit *y) {
    if (val % 4 != 0) {
        *y = val % 4;
        *x = (val - *y) / 4 + 2;
    }
    else {
        *y = 4;
        *x = (val - *y) / 4 + 2;
    }
}

CardAnswer recursive_guesser(CardValue x, CardSuit y, int l, int r) {
    CardAnswer ans = check_card_guess(x, y);
    if (ans == CARD_GUESS_IS_CORRECT) {
        return CARD_GUESS_IS_CORRECT;
    }
    if (ans == SECRET_CARD_IS_HIGHER) {
        l = get_card_value(x, y);
        int m = (l + r + 1) / 2;
        get_card_stats(m, &x, &y);
        return recursive_guesser(x, y, l, r);
    }
    if (ans == SECRET_CARD_IS_LOWER) {
        r = get_card_value(x, y);
        int m = (l + r) / 2;
        get_card_stats(m, &x, &y);
        return recursive_guesser(x, y, l, r);
    }

    return CARD_GUESS_INVALID;
}

int guess_card(void) {
    /* find the card using recursive search. */
    int l = get_card_value(CARD_VALUE_TWO, CARD_SUIT_SPADES);
    int r = get_card_value(CARD_VALUE_ACE, CARD_SUIT_HEARTS);
    int m = (l + r) / 2;
    CardValue x; CardSuit y;
    get_card_stats(m, &x, &y);
    CardAnswer ans = recursive_guesser(x, y, l, r);
    if (ans == CARD_GUESS_IS_CORRECT) return 1;
    return 0;
}

void recursive_hanoi_solver(int n, Tower source, Tower destination, Tower aux) {
    if (n == 1) {
        move_hanoi_disk(1, source, destination);
    }
    else if (n == 2) {
        move_hanoi_disk(1, source, aux);
        move_hanoi_disk(2, source, destination);
        move_hanoi_disk(1, aux, destination);
    }
    else {
        recursive_hanoi_solver(n - 1, source, aux, destination);
        move_hanoi_disk(n, source, destination);
        recursive_hanoi_solver(n - 1, aux, destination, source);
    }
}

void solve_towers_of_hanoi(int disk_count) {
    /* generate the optimal recursive move sequence. */
    recursive_hanoi_solver(disk_count, TOWER_WISDOM, TOWER_ENLIGHTENMENT, TOWER_INNER_PEACE);
}
