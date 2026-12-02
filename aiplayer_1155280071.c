#include <stdlib.h>
#include "aiplayer_1155280071.h"

// int is_valid_move_1155 (int userMove);
int try_matching_1155280071 (const int *board, int pos1, int pos2);
int has_match_1155280071 (const int * board);

int fallback_move_1155280071 (const int * board);
int count_adjacent_pairs_1155280071 (const int * board);
int eval_swap_score_1155280071 (const int board[100], int pos1, int pos2);

int ai_player_1155280071 (int K, const int * board) {
    if (board == NULL) {
        return 9495;
    }

    int best_score = 0;
    int best_move = -1;

    // scan from last
    for (int pos1 = 99; pos1 >= 0; pos1--) {

        if (pos1 % 10 > 0) {
            int pos2 = pos1 - 1;
            int score = eval_swap_score_1155280071(board, pos1, pos2);

            if (score > best_score) {
                best_score = score;
                best_move = pos1 * 100 + pos2;
            }
        }

        if (pos1 >= 10) {
            int pos2 = pos1 - 10;
            int score = eval_swap_score_1155280071(board, pos1, pos2);

            if (score > best_score) {
                best_score = score;
                best_move = pos1 * 100 + pos2;
            }
        }
    }

    if (best_move == -1) {
        return fallback_move_1155280071(board);
    }

    return best_move;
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


int fallback_move_1155280071(const int *board) {
    int base_pairs = count_adjacent_pairs_1155280071(board);
    int board_hash = 0;
    for (int i = 0; i < 100; i++) {
        board_hash = (board_hash * 131 + board[i] * (i + 1)) % 100;
    }

    int best_delta = -100000;
    int best_move = 1; // 00 and 01 fallback

    for (int offset = 0; offset < 100; offset++) {
        int pos1 = (board_hash + offset) % 100;

        // 1. Left neighbor in same row
        if (pos1 % 10 > 0) {
            int pos2 = pos1 - 1;
            if (board[pos1] != board[pos2]) {
                int copy[100];
                for (int i = 0; i < 100; i++) copy[i] = board[i];
                int tmp = copy[pos1]; copy[pos1] = copy[pos2]; copy[pos2] = tmp;

                int delta = count_adjacent_pairs_1155280071(copy) - base_pairs;
                if (delta > best_delta) {
                    best_delta = delta;
                    best_move = pos1 * 100 + pos2;
                }
            }
        }

        // 2. Top neighbor in same column
        if (pos1 >= 10) {
            int pos2 = pos1 - 10;
            if (board[pos1] != board[pos2]) {
                int copy[100];
                for (int i = 0; i < 100; i++) copy[i] = board[i];
                int tmp = copy[pos1]; copy[pos1] = copy[pos2]; copy[pos2] = tmp;

                int delta = count_adjacent_pairs_1155280071(copy) - base_pairs;
                if (delta > best_delta) {
                    best_delta = delta;
                    best_move = pos1 * 100 + pos2;
                }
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


int base_score_1155280071 (int L) {
    return (L * (L - 1)) / 2;
}


int eval_swap_score_1155280071(const int board[100], int pos1, int pos2) {
    int b[100];
    for (int i = 0; i < 100; i++) {
        b[i] = board[i];
    }

    int tmp = b[pos1];
    b[pos1] = b[pos2];
    b[pos2] = tmp;

    int score = 0;
    int has_5_plus = 0;
    int has_4 = 0;

    for (int i = 0; i < 100; i++) {
        int val = b[i];
        if (val == 0) continue;

        // Vertical
        if (i < 10 || b[i - 10] != val) {
            int len = 1;
            for (int j = i + 10; j <= 99 && b[j] == val; j += 10) {
                len++;
            }
            if (len >= 3) {
                score += base_score_1155280071(len);
                if (len >= 5) {
                    has_5_plus = 1;
                    score += 10;
                } else if (len == 4) {
                    has_4 = 1;
                }
            }
        }

        // Horizontal
        if (i % 10 == 0 || b[i - 1] != val) {
            int row_end = (i / 10) * 10 + 9;
            int len = 1;
            for (int j = i + 1; j <= row_end && b[j] == val; j++) {
                len++;
            }
            if (len >= 3) {
                score += base_score_1155280071(len);
                if (len >= 5) {
                    has_5_plus = 1;
                    score += 10;
                } else if (len == 4) {
                    has_4 = 1;
                }
            }
        }
    }

    if (score == 0) {
        return 0;
    }


    if (has_5_plus) {
        score += 1000;
    } else if (has_4) {
        score += 100;
    }

    return score;
}