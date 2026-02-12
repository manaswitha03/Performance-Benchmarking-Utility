# x86_64 Low-Level Hardware Diagnostic Suite
A collection of C and Inline Assembly tools for interfacing directly with Intel/AMD silicon.

 Features
- CPU Fingerprinting: Uses `CPUID` to extract vendor and model info.
- Thermal Analytics: Simulates MSR (Model Specific Register) parsing for Intel DTS.
- Micro-Benchmarking: Uses the `RDTSC` instruction for clock-cycle precision timing.
- Virtualization Detection: Probes the Hypervisor bit to detect VM environments.

 Tech Stack
- Language: C, x86_64 Inline Assembly
- Compiler: GCC (MinGW-w64 via MSYS2)
- Environment: Windows / POSIX

How to Run
1. Ensure GCC is installed.
2. Compile: `gcc hardware_pro.c -o hardware_pro`
3. Execute: `./hardware_pro`
