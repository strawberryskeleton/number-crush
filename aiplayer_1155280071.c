#include <stdlib.h>
#include "aiplayer_1155280071.h"

// int is_valid_move_1155 (int userMove);
int try_matching_1155280071 (const int *board, int pos1, int pos2);
int has_match_1155280071 (const int * board);

int fallback_move_1155280071 (const int * board);
int count_adjacent_pairs_1155280071 (const int * board);

int ai_player_1155280071 (int K, const int * board) {
    if (board == NULL) {
        return 9495;
        // something better than random default ig...
    }

    // scan from last
    for (int pos1 = 99; pos1 >= 0; pos1--) {

        if (pos1 % 10 > 0) {
            int pos2 = pos1 - 1;

            if (try_matching_1155280071(board, pos1, pos2)) {
                return pos1 * 100 + pos2;
            }
        }

        if (pos1 >= 10) {
            int pos2 = pos1 - 10;
            if (try_matching_1155280071(board, pos1, pos2)) {
                return pos1 * 100 + pos2;
            }
        }
    }

    return fallback_move_1155280071(board);
}


// int is_valid_move_1155 (int userMove) {
//
//     int pos1 = userMove / 100;
//     int pos2 = userMove % 100;
//
//     // printf("pos 1: %d, pos 2: %d\n", pos1, pos2);
//
//     if (pos1 < 0 || pos2 < 0 || pos1 >= 100 || pos2 >= 100 || pos1 == pos2) {
//         return 0;
//     }
//
//     int diff = abs(pos1 - pos2);
//
//     if (diff == 1 || diff == 10) {
//         return 1;
//     }
//     else {
//         // printf("Invalid Move!\n");
//         return 0;
//     }
// }

int try_matching_1155280071(const int *board, int pos1, int pos2) {
    int copy[100];

    for (int i = 0; i < 100; i++) {
        copy[i] = board[i];
    }

    int temp = copy[pos1];
    copy[pos1] = copy[pos2];
    copy[pos2] = temp;

    return has_match_1155280071(copy);
}

int has_match_1155280071 (const int * board) {

    // HORIZONTAL MATCHES
    for (int row = 0; row < 100; row += 10) {

        for (int col = 0; col <= 7; ) {
            int val = board[row + col];

            if (val == 0) {
                col++;
                continue;
            }

            int len = 1;

            while (col + len < 10 && board[row+col+len] == val) {
                len++;
            }

            if (len >= 3) {
                return 1;
            }

            col += len;
        }
    }

    // VERTICAL MATCHES
    for (int col = 0; col < 10; col++) {

        for (int row = 0; row <= 7; ) {

            int val = board[row*10 + col];

            if (val == 0) {
                row++;
                continue;
            }

            int len = 1;

            while (row + len < 10 && board[(row+len) * 10 + col] == val) {
                len++;
            }

            if (len >= 3) {
                return 1;
            }

            row += len;
        }
    }

    return 0;
}


int fallback_move_1155280071 (const int * board) {
    int board_hash = 0;

    for (int i = 0; i < 100; i++) {
        board_hash = (board_hash * 31 + board[i] + i) % 100;
    }

    int best_pair_score = -1;
    int best_move = 9495;


    for (int offset = 0; offset < 100; offset++) {
        int pos1 = (board_hash + offset) % 100;

        // with left cell
        if (pos1 % 10 > 0) {
            int pos2 = pos1 - 1;

            int copy[100];
            for (int i = 0; i < 100; i++) {
                copy[i] = board[i];
            }

            int temp = copy[pos1];
            copy[pos1] = copy[pos2];
            copy[pos2] = temp;

            int score = count_adjacent_pairs_1155280071(copy);
            if (score > best_pair_score) {
                best_pair_score = score;
                best_move = pos1 * 100 + pos2;
            }
        }

        // with top cell
        if (pos1 >= 10) {
            int pos2 = pos1 - 10;

            int copy[100];
            for (int i = 0; i < 100; i++) {
                copy[i] = board[i];
            }

            int temp = copy[pos1];
            copy[pos1] = copy[pos2];
            copy[pos2] = temp;

            int score = count_adjacent_pairs_1155280071(copy);
            if (score > best_pair_score) {
                best_pair_score = score;
                best_move = pos1 * 100 + pos2;
            }
        }
    }

    return best_move;
}

int count_adjacent_pairs_1155280071 (const int * board) {
    int pairs = 0;

    for (int i = 0; i < 100; i++) {
        int val = board[i];

        if (val == 0) continue;

        if (i%10 < 9 && board[i+1] == val) {
            pairs++;
        }
        if (i < 90 && board[i+10] == val) {
            pairs++;
        }
    }

    return pairs;
}