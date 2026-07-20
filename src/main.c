#include <stdio.h>
#include "cpu_sim.h"

int main() {
    printf("====================================================\n");
    printf("  CHRONOS TIME-REVERSAL DEBUGGER (C)\n");
    printf("  Thermodynamically Reversible Virtual Machine\n");
    printf("====================================================\n\n");

    VirtualCPU* cpu = create_cpu();
    
    printf("[Sim] Initial State:\n");
    print_registers(cpu);
    
    printf("\n[Sim] Simulating Program Execution (Forward in Time)...\n");
    execute_add(cpu, 0, 15); // EAX += 15
    execute_add(cpu, 1, 42); // EBX += 42
    execute_add(cpu, 0, 5);  // EAX += 5
    
    printf("\n[Sim] State after execution:\n");
    print_registers(cpu);
    
    printf("\n[Sim] DETECTED BUG! Reversing Time (Backward Execution)...\n");
    
    // Undo last instruction
    execute_reverse_step(cpu);
    print_registers(cpu);
    
    // Undo another instruction
    execute_reverse_step(cpu);
    print_registers(cpu);
    
    printf("\n[Sim] Successfully reversed entropy. Debugger active at previous state.\n");
    
    return 0;
}
