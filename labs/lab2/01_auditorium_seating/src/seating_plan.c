#include "seating_plan.h"
#include <stdlib.h>

// TODO: Add requested input checks, have proper exit/fail function that you call
int load_seating_plan(FILE *input_file, SeatingPlan *seating_plan) {
    /* validate, allocate, and load all physical rows. */
    if (fscanf(input_file, " %d ", &seating_plan->row_count) != 1) return 0;
    seating_plan->rows = malloc(seating_plan->row_count * sizeof(SeatRow));
    if (!seating_plan->rows) return 0;
    seating_plan->seat_states = malloc(seating_plan->row_count * sizeof(SeatState*));
    if (!seating_plan->seat_states) {
        free(seating_plan->rows);
        return 0;
    }
    for (int i = 0; i < seating_plan->row_count; i++) {
        SeatRow curr_row = {'\0', 0};
        if (fscanf(input_file, " %c ", &curr_row.label) != 1) {
            for (int k = 0; k < i; k++) {
                free(seating_plan->seat_states[k]);
            }
            free(seating_plan->rows);
            free(seating_plan->seat_states);
            return 0;
        }
        if (fscanf(input_file, " %d ", &curr_row.seat_count) != 1) {
            for (int k = 0; k < i; k++) {
                free(seating_plan->seat_states[k]);
            }
            free(seating_plan->rows);
            free(seating_plan->seat_states);
            return 0;
        }
        seating_plan->rows[i] = curr_row;
        seating_plan->seat_states[i] = malloc(curr_row.seat_count * sizeof(SeatState));
        if (!seating_plan->seat_states[i]) {
            for (int k = 0; k < i; k++) {
                free(seating_plan->seat_states[k]);
            }
            free(seating_plan->rows);
            free(seating_plan->seat_states);
            return 0;
        }
        for (int j = 0; j < curr_row.seat_count; j++) {
            if (fscanf(input_file, " %d ", &seating_plan->seat_states[i][j]) != 1) {
                for (int k = 0; k <= i; k++) {
                    free(seating_plan->seat_states[k]);
                }
                free(seating_plan->rows);
                seating_plan->rows = NULL;
                free(seating_plan->seat_states);
                seating_plan->seat_states = NULL;
                seating_plan->row_count = 0;
                return 0;
            }
        }
    }

    return 1;
}

int reserve_group_seats(SeatingPlan *seating_plan,
                        int group_size,
                        int *selected_row_index,
                        int *first_seat_index) {
    /* find, select, and occupy the required consecutive block. */
    for (int i = 0; i < seating_plan->row_count; i++) {
        int available_consecutive_seats = 0;
        int distance_from_center;
        int suitable_found = 0;
        int row_center_doubled = seating_plan->rows[i].seat_count - 1;
        for (int j = 0; j < seating_plan->rows[i].seat_count; j++) {
            int group_center_doubled = -1;
            if (seating_plan->seat_states[i][j] == SEAT_AVAILABLE) {
                available_consecutive_seats++;
            }
            else {
                available_consecutive_seats = 0;
            }
            if (available_consecutive_seats >= group_size) {
                group_center_doubled = 2 * (j - group_size + 1) + group_size - 1;
                if (suitable_found && abs(distance_from_center) <= abs(group_center_doubled - row_center_doubled)) {
                    break;
                }
                else {
                    suitable_found = 1;
                    distance_from_center = group_center_doubled - row_center_doubled;
                }

            }
        }
        if (suitable_found) {
            *selected_row_index = i;
            *first_seat_index = (row_center_doubled + distance_from_center - group_size + 1) / 2;

            for (int j = 0; j < group_size; j++) {
                seating_plan->seat_states[i][j + *first_seat_index] = SEAT_OCCUPIED;
            }
            return 1;
        }


    }
    *selected_row_index = NO_SELECTION;
    *first_seat_index = NO_SELECTION;

    return 0;
}

SeatState **build_centered_seating_map(const SeatingPlan *seating_plan,
                                       int *map_column_count) {
    /* TODO: build the padded map without changing physical seat numbering. */
    int max_seats_in_row = 0;
    for (int i = 0; i < seating_plan->row_count; i++) {
        if (seating_plan->rows[i].seat_count > max_seats_in_row) max_seats_in_row = seating_plan->rows[i].seat_count;
    }
    *map_column_count = max_seats_in_row;

    SeatState** centered_map = malloc(seating_plan->row_count * sizeof(SeatState*));
    if (!centered_map) {
        return NULL;
    }

    for (int i = 0; i < seating_plan->row_count; i++) {
        int total_padding = max_seats_in_row - seating_plan->rows[i].seat_count;
        int left_padding  = total_padding / 2;
        int right_padding = total_padding - left_padding;

        centered_map[i] = malloc(max_seats_in_row * sizeof(SeatState));
        if (!centered_map[i]) {
            for (int k = 0; k < i; k++) {
                free(centered_map[k]);
            }
            free(centered_map);
            return NULL;
        }

        for (int j = 0; j < left_padding; j++) {
            centered_map[i][j] = NO_SEAT;
        }
        for (int j = 0; j < seating_plan->rows[i].seat_count; j++) {
            centered_map[i][j + left_padding] = seating_plan->seat_states[i][j];
        }
        for (int j = 0; j < right_padding; j++) {
            centered_map[i][j + left_padding + seating_plan->rows[i].seat_count] = NO_SEAT;
        }
    }
    return centered_map;
}

void destroy_seating_plan(SeatingPlan *seating_plan) {
    if (seating_plan == NULL) return;
    for (int i = 0; i < seating_plan->row_count; i++) {
        free(seating_plan->seat_states[i]);
    }
    free(seating_plan->seat_states);
    free(seating_plan->rows);
    seating_plan->seat_states = NULL;
    seating_plan->rows = NULL;
    seating_plan->row_count = 0;
}

void destroy_seating_map(SeatState *seating_map[], int map_row_count) {
    /* release every seating-map row and then its row-pointer array. */
    if (seating_map == NULL) return;
    for (int i = 0; i < map_row_count; i++) {
        free(seating_map[i]);
    }
    free(seating_map);
}
