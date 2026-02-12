#include <stdio.h>

void analyze_thermal_data(unsigned long long msr_value) {
    printf("============================================\n");
    printf("   INTEL MSR 0x19C THERMAL DATA ANALYSIS    \n");
    printf("============================================\n");

    // Bit 31: Reading Valid
    int valid = (msr_value >> 31) & 0x1;
    
    // Bits 16-22: Digital Readout (DTS)
    int dts_readout = (msr_value >> 16) & 0x7F;
    
    // Assume T-Junction is 100C
    int t_junction = 100;
    int current_temp = t_junction - dts_readout;

    printf("Raw Hex:      0x%llx\n", msr_value);
    printf("Status:       %s\n", valid ? "VALID" : "INVALID");
    printf("DTS Readout:  %d (offset from Max)\n", dts_readout);
    printf("Core Temp:    %d°C\n", current_temp);

    // Bit 0: Thermal Throttling Status
    int throttle = msr_value & 0x1;
    printf("Throttling:   %s\n", throttle ? "YES (CRITICAL)" : "NO (SAFE)");
    printf("============================================\n");
}

int main() {
    // Simulated Hex value from an Intel CPU
    // 0x88320000 -> Valid bit set, DTS is 0x32 (50 decimal)
    unsigned long long mock_msr = 0x88320000; 

    analyze_thermal_data(mock_msr);

    return 0;
}