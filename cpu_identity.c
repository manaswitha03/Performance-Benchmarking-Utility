 #include <stdio.h>

int main() {
    unsigned int eax, ebx, ecx, edx;

    // We load EAX with 0 to ask the CPU for the "Vendor ID String"
    eax = 0;
    __asm__ (
        "cpuid"
        : "=a"(eax), "=b"(ebx), "=c"(ecx), "=d"(edx)
        : "a"(eax)
    );

    // The vendor string is 12 characters long, stored in EBX, EDX, and ECX
    char vendor[13];
    *(unsigned int*)&vendor[0] = ebx;
    *(unsigned int*)&vendor[4] = edx;
    *(unsigned int*)&vendor[8] = ecx;
    vendor[12] = '\0';

    printf("====================================\n");
    printf("     HARDWARE IDENTITY PROBE        \n");
    printf("====================================\n");
    printf("CPU Vendor: %s\n", vendor);

    // Now we load EAX with 1 to get Family, Model, and Stepping
    eax = 1;
    __asm__ (
        "cpuid"
        : "=a"(eax), "=b"(ebx), "=c"(ecx), "=d"(edx)
        : "a"(eax)
    );
    // Bit-masking to extract specific hardware versions
    int stepping = eax & 0xF;
    int model = (eax >> 4) & 0xF;
    int family = (eax >> 8) & 0xF;

    printf("CPU Family: %d\n", family);
    printf("CPU Model:  %d\n", model);
    printf("Stepping:   %d\n", stepping);
    printf("====================================\n");

    return 0;
}