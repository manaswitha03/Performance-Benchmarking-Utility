#include <stdio.h>
#include <stdlib.h> // Required for system("cls")

void print_header() {
    system("cls"); // Clears the Windows terminal screen
    printf("============================================\n");
    printf("       INTEL/AMD SYSTEM MONITOR v1.0       \n");
    printf("============================================\n");
}

void get_cpu_identity() {
    unsigned int eax, ebx, ecx, edx;
    __asm__ ("cpuid" : "=a"(eax), "=b"(ebx), "=c"(ecx), "=d"(edx) : "a"(0));

    char vendor[13];
    *(unsigned int*)&vendor[0] = ebx;
    *(unsigned int*)&vendor[4] = edx;
    *(unsigned int*)&vendor[8] = ecx;
    vendor[12] = '\0';

    printf("[IDENTITY]\n");
    printf("  Processor Vendor: %s\n", vendor);

    __asm__ ("cpuid" : "=a"(eax), "=b"(ebx), "=c"(ecx), "=d"(edx) : "a"(1));
    printf("  Family/Model:     %d / %d\n", (eax >> 8) & 0xF, (eax >> 4) & 0xF);
    printf("--------------------------------------------\n");
}

void show_thermal_status(unsigned long long mock_msr) {
    int valid = (mock_msr >> 31) & 0x1;
    int dts_readout = (mock_msr >> 16) & 0x7F;
    int current_temp = 100 - dts_readout;

    printf("[THERMAL SENSORS]\n");
    printf("  Status:      %s\n", valid ? "ONLINE" : "OFFLINE");
    printf("  Core Temp:   %d C\n", current_temp);
    
    // Simple logic for a "Status Bar"
    printf("  Thermal:     [");
    for(int i=0; i<20; i++) {
        if(i < (current_temp/5)) printf("#");
        else printf("-");
    }
    printf("]\n");
    
    if(current_temp > 85) printf("  WARNING: High temperature detected!\n");
    printf("--------------------------------------------\n");
}

int main() {
    // Simulated live data
    unsigned long long fake_data = 0x88400000; // This results in 36 degrees

    print_header();
    get_cpu_identity();
    show_thermal_status(fake_data);

    printf("\nPress any key to exit...");
    getchar(); // Keeps the window open
    return 0;
}