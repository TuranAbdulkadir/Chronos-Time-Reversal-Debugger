#ifndef CPU_SIM_H
#define CPU_SIM_H

#include <stdint.h>
#include <stdio.h>
#include "delta_encoder.h"

// Simplified x86-like CPU
typedef struct {
    uint32_t registers[8]; // EAX, EBX, ECX, EDX, ESI, EDI, EBP, ESP
    uint32_t pc;           // Program Counter
    TimeTape* time_tape;
} VirtualCPU;

VirtualCPU* create_cpu() {
    VirtualCPU* cpu = (VirtualCPU*)malloc(sizeof(VirtualCPU));
    for (int i=0; i<8; i++) cpu->registers[i] = 0;
    cpu->pc = 0;
    cpu->time_tape = init_time_tape();
    return cpu;
}

void execute_add(VirtualCPU* cpu, int dest_reg, uint32_t value) {
    printf("[CPU] Forward: ADD R%d, %u\n", dest_reg, value);
    
    // Save state BEFORE modifying, to allow perfect time reversal
    record_state_change(cpu->time_tape, dest_reg, cpu->registers[dest_reg]);
    
    // Execute
    cpu->registers[dest_reg] += value;
    cpu->pc++;
}

void execute_reverse_step(VirtualCPU* cpu) {
    DeltaNode* prev_state = pop_state(cpu->time_tape);
    if (prev_state == NULL) {
        printf("[CPU] Cannot reverse time further. Reached genesis state.\n");
        return;
    }
    
    printf("[CPU] Reverse: Restoring R%d to %u\n", prev_state->register_index, prev_state->old_value);
    
    // Reverse time
    cpu->registers[prev_state->register_index] = prev_state->old_value;
    cpu->pc--;
    
    free(prev_state);
}

void print_registers(VirtualCPU* cpu) {
    printf("--- CPU STATE (PC: %u) ---\n", cpu->pc);
    for(int i=0; i<4; i++) {
        printf("R%d: %u   ", i, cpu->registers[i]);
    }
    printf("\n--------------------------\n");
}

#endif // CPU_SIM_H
