#include <stdio.h>

void check_vm() {
    unsigned int eax, ebx, ecx, edx;

    // Call CPUID with EAX = 1 (Feature Information)
    __asm__ (
        "cpuid"
        : "=a"(eax), "=b"(ebx), "=c"(ecx), "=d"(edx)
        : "a"(1)
    );

    // Bit 31 of ECX is the "Hypervisor Present Bit"
    // We shift right 31 times and mask with 1
    int is_vm = (ecx >> 31) & 1;

    printf("====================================\n");
    printf("     SECURITY & VIRTUALIZATION      \n");
    printf("====================================\n");
    
    if (is_vm) {
        printf("RESULT: [VIRTUAL MACHINE DETECTED]\n");
        printf("Status: Code is running under a Hypervisor.\n");
    } else {
        printf("RESULT: [PHYSICAL HARDWARE DETECTED]\n");
        printf("Status: Code is running directly on Silicon.\n");
    }
    printf("====================================\n");
}

int main() {
    check_vm();
    return 0;
}