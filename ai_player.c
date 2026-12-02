#include <stdlib.h>
#include "ai_player.h"

// int is_valid_move_1155 (int userMove);
int try_matching_1155 (const int *board, int pos1, int pos2);
int has_match_1155 (const int * board);


int ai_player_1155 (int K, const int * board) {
    if (board == NULL) {
        return 9495;
        // something better than random default ig...
    }

    // scan from last
    for (int pos1 = 99; pos1 >= 0; pos1--) {

        if (pos1 % 10 > 0) {
            int pos2 = pos1 - 1;

            if (try_matching_1155(board, pos1, pos2)) {
                return pos1 * 100 + pos2;
            }
        }

        if (pos1 >= 10) {
            int pos2 = pos1 - 10;
            if (try_matching_1155(board, pos1, pos2)) {
                return pos1 * 100 + pos2;
            }
        }
    }

    return 9495;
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

int try_matching_1155(const int *board, int pos1, int pos2) {
    int copy[100];

    for (int i = 0; i < 100; i++) {
        copy[i] = board[i];
    }

    int temp = copy[pos1];
    copy[pos1] = copy[pos2];
    copy[pos2] = temp;

    return has_match_1155(copy);
}

int has_match_1155 (const int * board) {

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