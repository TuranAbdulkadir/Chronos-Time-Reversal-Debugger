#ifndef DELTA_ENCODER_H
#define DELTA_ENCODER_H

#include <stdint.h>
#include <stdlib.h>

// Records ONLY the changes (deltas) between CPU cycles to save memory
// For example, if ADD EAX, EBX is executed, we only save the old value of EAX

typedef struct DeltaNode {
    uint32_t register_index;
    uint32_t old_value;
    struct DeltaNode* prev;
} DeltaNode;

typedef struct {
    DeltaNode* head;
    uint64_t total_cycles;
} TimeTape;

TimeTape* init_time_tape() {
    TimeTape* tape = (TimeTape*)malloc(sizeof(TimeTape));
    tape->head = NULL;
    tape->total_cycles = 0;
    return tape;
}

void record_state_change(TimeTape* tape, uint32_t reg_idx, uint32_t old_val) {
    DeltaNode* node = (DeltaNode*)malloc(sizeof(DeltaNode));
    node->register_index = reg_idx;
    node->old_value = old_val;
    node->prev = tape->head;
    tape->head = node;
    tape->total_cycles++;
}

DeltaNode* pop_state(TimeTape* tape) {
    if (tape->head == NULL) return NULL;
    DeltaNode* node = tape->head;
    tape->head = node->prev;
    tape->total_cycles--;
    return node;
}

#endif // DELTA_ENCODER_H
