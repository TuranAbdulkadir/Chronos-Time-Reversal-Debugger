# Chronos-Time-Reversal-Debugger ⏳⏪

![Architecture](https://img.shields.io/badge/Architecture-VM%2FDebugger-blue)
![Language](https://img.shields.io/badge/Core-C-orange)
![License](https://img.shields.io/badge/License-MIT-green)

A CPU Simulator and Debugger that allows **thermodynamically reversible execution**. 

Standard CPU execution loses information (entropy increases), making it impossible to run a binary backwards natively. Chronos bypasses this by utilizing a "Time Tape" based on Delta Encoding. It records only the micro-state changes of CPU registers before each instruction.

## 🚀 System Architecture

```mermaid
graph TD
    subgraph Execution Pipeline
        Fetch[Fetch Instruction]
        Decode[Decode Opcode]
        Exec[Execute Forward]
    end
    
    subgraph Entropy Reversal Engine
        Record[Record Register State Delta]
        Tape[Push to Time Tape]
        Pop[Pop Delta State]
        Rev[Execute Reverse]
    end
    
    Fetch --> Decode
    Decode --> Record
    Record --> Tape
    Record --> Exec
    
    Pop --> Rev
    Tape --> Pop
```

### Core Components
1. **CPU Simulator (`src/cpu_sim.h`):** A virtual x86-like environment maintaining program counter and register state.
2. **Delta Encoder (`src/delta_encoder.h`):** A highly optimized linked-list memory structure that compresses CPU state changes, allowing billions of instructions to be recorded with minimal RAM usage.

## 🛠️ Build & Run

```bash
make
./chronos
```

## 👨‍💻 Author
**Abdulkadir Turan** - Systems & VM Architect

## 📜 License
MIT License.
