
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

#include "tinymt32.h"

#define USE_AI_BOT 1

#if USE_AI_BOT
#include "ai_player.h"
#endif

tinymt32_t state;
uint32_t pseudo_seed = 0;
int K;


void generate_new_board (int board[100]);
void print_board (int board[100]);

int elim_matches(int board[100], int round_num, int is_print_rounds, int *step_score, int *total_num_elim);
void drop_numbers (int board[100]);
void fill_empty_spots (int board[100]);
int elim_all_matches (int board[100], int is_print_rounds, int *total_num_elim);

int get_user_move (void);
int is_valid_move (int userMove);
void swap_operation (int board[100], int userMove);

int base_score (int L);

void initialize_board (int board[100]);
void game_loop (int board[100]);

int
main (void) {
    // freopen("output2.txt", "w", stdout);

    int board[100] = {0};
    // int num_swaps = 0;
    // int total_score = 0;

    printf("Please enter K:\n");
    scanf("%d", &K);

    printf("Please enter a seed number:\n");
    scanf("%u", &pseudo_seed);
    tinymt32_init(&state, pseudo_seed);

    printf("Welcome to Number Crush! (K = %d, 100 swaps in total)\n", K);
    printf("Enter each swap as a four-digit number, e.g. 2122 swaps the numbers at cells 21 and 22.\n");

    // int random_int = tinymt32_generate_uint32(&state) % K + 1;
    // printf("%d", random_int);

    // printf("===============\n");
    initialize_board(board);
    // printf("===============\n");

    game_loop(board);

    // int curr_move = get_user_move();
    // swap_operation(board, curr_move);


    return 0;
}


void generate_new_board (int board[100]) {

    for (int i = 0; i < 100; i++) {
        if (board[i] == 0) {
            board[i] = tinymt32_generate_uint32(&state) % K + 1;
        }
    }

}

void print_board (int board[100]) {
    printf("    0 1 2 3 4 5 6 7 8 9\n");
    printf("   --------------------\n");

    for (int i = 0; i < 100; i += 10) {
        printf("%d |", i / 10);

        for (int j = 0; j < 10; j++) {
            printf(" %d", board[i+j]);
        }

        printf("\n");
    }
}


int elim_matches(int board[100], int round_num, int is_print_rounds, int *step_score, int *total_num_elim) {
    int to_clear[100] = {0};
    int isElim = 0;
    // *sum_r_base_score = 0;
    // *cleared_count = 0;


    // for each cell
    for (int i = 0; i < 100; i++) {
        int curr_num = board[i];

        if (curr_num == 0) continue;

        // VERTICAL RUN - for cells top to bottom till last[90], each next is i+10
        if (i < 10 || board[i-10] != curr_num) {
            int match_count_V = 1;
            int col = i % 10;

            for (int j = i+10; j <= 99; j += 10) {
                if (board[j] == curr_num) {
                    match_count_V++;
                }
                else {
                    break;
                }
            }


            if (match_count_V >= 3) {
                int run_points = round_num * base_score(match_count_V);
                *step_score += run_points;
                int newly_cleared = 0;
                // *sum_r_base_score += base_score(match_count_V);

                // set match to zero
                if (match_count_V >= 5) {
                    for (int r = 0; r < 10; r++) {
                        int index = r*10 + (i%10);
                        if (!to_clear[index]) {
                            to_clear[index] = 1;
                            newly_cleared++;
                        }
                    }

                    if (is_print_rounds) {
                        printf("[round %d] 5-in-a-column at col %d: the ENTIRE column is eliminated! (+%d points)\n",
                               round_num, col, run_points);
                        if (total_num_elim != NULL) {
                            *total_num_elim += newly_cleared;
                        }
                    }
                }
                else {
                    for (int j = i; j < i + match_count_V*10; j += 10) {
                        if (!to_clear[j]) {
                            to_clear[j] = 1;
                            newly_cleared++;
                        }
                    }

                    if (is_print_rounds) {
                        printf("[round %d] %d numbers are eliminated! (+%d points)\n",
                               round_num, match_count_V, run_points);
                        if (total_num_elim != NULL) {
                            *total_num_elim += newly_cleared;
                        }
                    }
                }
                // calc_score(match_count_V, total_score);
            }
        }

        // HORIZONTAL RUN - for cells left to right till last[i/10 + 9]
        if (i % 10 == 0 || board[i-1] != curr_num) {
            int match_count_H = 1;
            int row = i / 10;
            int row_start = row * 10;
            int row_end = row_start + 9;

            for (int j = i+1; j <= row_end; j++) {
                if (board[j] == curr_num) {
                    match_count_H++;
                }
                else {
                    break;
                }
            }


            if (match_count_H >= 3) {
                int run_points = round_num * base_score(match_count_H);
                *step_score += run_points;
                int newly_cleared = 0;
                // *sum_r_base_score += base_score(match_count_H);

                // set match to zero
                if (match_count_H >= 5) {
                    // int row_start = (i / 10) * 10;
                    for (int j = row_start; j <= row_start+9; j++) {
                        if (!to_clear[j]) {
                            to_clear[j] = 1;
                            newly_cleared++;
                        }
                    }

                    if (is_print_rounds) {
                        printf("[round %d] 5-in-a-row at row %d: the ENTIRE row is eliminated! (+%d points)\n",
                               round_num, row, run_points);
                        if (total_num_elim != NULL) {
                            *total_num_elim += newly_cleared;
                        }
                    }
                }
                else {
                    for (int j = i; j < i + match_count_H; j++) {
                        if (!to_clear[j]) {
                            to_clear[j] = 1;
                            newly_cleared++;
                        }
                    }
                    if (is_print_rounds) {
                        printf("[round %d] %d numbers are eliminated! (+%d points)\n", round_num, match_count_H, run_points);
                        if (total_num_elim != NULL) {
                            *total_num_elim += newly_cleared;
                        }
                    }
                }
                // calc_score(match_count_H, total_score);
            }

        }


    }


    // clear board values from to_clear
    for (int i = 0; i < 100; i++) {
        if (to_clear[i] == 1) {
            board[i] = 0;
            // (*cleared_count)++;
            isElim = 1;
        }
    }

    if (!isElim) {
        return 0;
    }
    else {
        return 1;
    }
}

void drop_numbers (int board[100]) {

    // for each cell, starting from last to first
    // for (int i = 99; i >= 0; i--) {
    //
    //     if (board[i] == 0) {
    //
    //         int curr_pos = i;
    //
    //         while (curr_pos > 9) {
    //             board[curr_pos] = board[curr_pos - 10];
    //             curr_pos -= 10;
    //         }
    //
    //         if (curr_pos < 10) {
    //             board[curr_pos] = 0;
    //         }
    //     }
    //
    // }

    // for each col
    for (int col = 0; col <= 9; col++) {
        int start_from = 9;

        // for each row, from bottom
        for (int row = 9; row >= 0; row--) {
            int index = row * 10 + col;

            if (board[index] != 0) {
                board[start_from * 10 + col] = board[index];
                start_from--;
            }
        }

        // fill all the rest
        for (int i = start_from; i >= 0; i--) {
            board[i * 10 + col] = 0;
        }
    }

    // printf("Drop numbers down\n");
    // print_board(board);

}

void fill_empty_spots (int board[100]) {
    // for each row, top to bottom
    for (int i = 0; i < 100; i += 10) {

        // for each col, left to right
        for (int j = 0; j < 10; j++) {

            if (board[i+j] == 0) {
                board[i+j] = tinymt32_generate_uint32(&state) % K + 1;
            }
        }
    }

    // printf("Fill empty spots\n");
    // print_board(board);
}

int elim_all_matches (int board[100], int is_print_rounds, int *total_num_elim) {
    int round_num = 1;
    int step_score = 0;
    int round_base = 0;
    int cleared_count = 0;

    // while (elim_matches(board, &round_base, &cleared_count) == 1) {
    //     int round_score = round_num * round_base;
    //     step_score += round_score;
    //
    //     if (is_print_rounds) {
    //         printf("[round %d] %d numbers are eliminated! (+%d points)\n", round_num, cleared_count, round_score);
    //
    //         if (total_num_elim != NULL) {
    //             *total_num_elim += cleared_count;
    //         }
    //     }
    //
    //     round_num++;
    //     // elim_matches(board);
    //     drop_numbers(board);
    //     fill_empty_spots(board);
    //     // printf("elim_all matches call done\n");
    // }

    while (elim_matches(board, round_num, is_print_rounds, &step_score, total_num_elim) == 1) {
        round_num++;
        drop_numbers(board);
        fill_empty_spots(board);
    }

    if (is_print_rounds) {
        printf("Score obtained in this step: %d\n", step_score);
    }

    return step_score;
}



int get_user_move () {
    int userMove = 0;

    // printf("Enter your move: ");
    // scanf("%d", &userMove);
    //
    // int is_valid = is_valid_move(userMove);
    //
    // if (is_valid) {
    //     return userMove;
    // }
    // else {
    //     while (is_valid != 1) {
    //         get_user_move();
    //     }
    // }

    while (1) {
        printf("Please enter swapping locations:\n");
        scanf("%d", &userMove);

        if (is_valid_move(userMove)) {
            return userMove;
        }
        else {
            printf("invalid move\n");
        }
    }
}

int is_valid_move (int userMove) {

    int pos1 = userMove / 100;
    int pos2 = userMove % 100;

    // printf("pos 1: %d, pos 2: %d\n", pos1, pos2);

    if (pos1 < 0 || pos2 < 0 || pos1 >= 100 || pos2 >= 100 || pos1 == pos2) {
        return 0;
    }

    int diff = abs(pos1 - pos2);

    if (diff == 1 || diff == 10) {
        return 1;
    }
    else {
        // printf("Invalid Move!\n");
        return 0;
    }
}

void swap_operation (int board[100], int userMove) {
    int pos1 = userMove / 100;
    int pos2 = userMove % 100;

    // int pos1_r = pos1 / 10;
    // int pos1_c = pos1 % 10;
    //
    // int pos2_r = pos2 / 10;
    // int pos2_c = pos2 % 10;

    printf("Numbers at %02d and %02d are swapped.\n", pos1, pos2);

    int temp = board[pos1];
    board[pos1] = board[pos2];
    board[pos2] = temp;

    // print_board(board);
}


// int calc_score (int board[100]) {
//
// }

int base_score (int L) {
    return (L * (L - 1) / 2);
}


void initialize_board (int board[100]) {

    generate_new_board(board);
    // printf("inital board\n");
    // print_board(board);

    // printf("==========================\n");

    // elim_matches(board);
    // print_board(board);
    //
    // printf("==========================\n");
    //
    // drop_numbers(board);
    // print_board(board);
    //
    // printf("==========================\n");
    //
    // fill_empty_spots(board);
    // print_board(board);

    elim_all_matches(board, 0, NULL);
    // print_board(board);
}

// void game_loop (int board[100]) {
//     int curr_step = 1;
//     int total_score = 0;
//     int total_num_elim = 0;
//
//     for (curr_step; curr_step <= 100; curr_step++) {
//
//         printf("\n");
//         printf("############## STEP %d ###############\n", curr_step);
//         printf("Total score: %d\n", total_score);
//         print_board(board);
//         printf("\n");
//
//         int curr_move = get_user_move();
//         swap_operation(board, curr_move);
//
//         int step_score = elim_all_matches(board, 1, &total_num_elim);
//         // printf("Score obtained in this step: %d\n\n", step_score);
//         total_score += step_score;
//     }
//
//
//     printf("\n============== GAME OVER ==============\n");
//     printf("Total score: %d\n", total_score);
//     printf("Total numbers eliminated: %d\n", total_num_elim);
//     printf("Final game board:\n");
//     print_board(board);
// }


void game_loop (int board[100]) {
    int curr_step = 1;
    int total_score = 0;
    int total_num_elim = 0;

    for (curr_step; curr_step <= 100; curr_step++) {

        printf("\n");
        printf("############## STEP %d ###############\n", curr_step);
        printf("Total score: %d\n", total_score);
        print_board(board);
        printf("\n");

        int curr_move = -1;

#if USE_AI_BOT
        printf("Please enter swapping locations:\n");

        curr_move = ai_player_1155(K, board);
        // if (!is_valid_move(curr_move)) {
        //     printf("invalid move\n");
        //     curr_move = 0001;
        // }
#else
        curr_move = get_user_move();
        if (curr_move < 0) {
            break;
        }
#endif

         swap_operation(board, curr_move);

        int step_score = elim_all_matches(board, 1, &total_num_elim);
        // printf("Score obtained in this step: %d\n\n", step_score);
        total_score += step_score;
    }


    printf("\n============== GAME OVER ==============\n");
    printf("Total score: %d\n", total_score);
    printf("Total numbers eliminated: %d\n", total_num_elim);
    printf("Final game board:\n");
    print_board(board);
}