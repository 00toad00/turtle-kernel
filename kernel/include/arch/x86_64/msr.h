#pragma once

#include <stdint.h>

static inline uint64_t rdmsr(uint32_t msr) {
    uint32_t lo, hi;
    asm volatile("rdmsr" : "=a"(lo), "=d"(hi) : "c"(msr));
    return ((uint64_t)hi << 32) | lo;
}

static inline void wrmsr(uint32_t msr, uint64_t value) {
    asm volatile("wrmsr" 
                :: "c"(msr), "a"((uint32_t)value), "d"((uint32_t)(value >> 32)) 
                : "memory");

}

#define MSR_IA32_PLATFORM_ID              0x017
#define MSR_IA32_FEATURE_CONTROL          0x03A
#define MSR_IA32_BIOS_UPDT_TRIG           0x079
#define MSR_IA32_BIOS_SIGN_ID             0x08B
#define MSR_IA32_MCU_ENUMERATION          0x07B
#define MSR_IA32_CORE_CAPABILITIES        0x0CF
#define MSR_IA32_ARCH_CAPABILITIES        0x10A

#define MSR_IA32_TIME_STAMP_COUNTER       0x010
#define MSR_IA32_TSC_ADJUST               0x03B
#define MSR_IA32_MPERF                    0x0E7
#define MSR_IA32_APERF                    0x0E8
#define MSR_IA32_TSC_DEADLINE             0x6E0
#define MSR_IA32_TSC_AUX                  0xC0000103

#define MSR_IA32_APIC_BASE                0x01B
#define MSR_IA32_X2APIC_BASE              0x800
#define MSR_IA32_XAPIC_DISABLE_STATUS     0x0BD

#define MSR_IA32_EFER                     0xC0000080
#define MSR_IA32_STAR                     0xC0000081
#define MSR_IA32_LSTAR                    0xC0000082
#define MSR_IA32_CSTAR                    0xC0000083
#define MSR_IA32_FMASK                    0xC0000084
#define MSR_IA32_FS_BASE                  0xC0000100
#define MSR_IA32_GS_BASE                  0xC0000101
#define MSR_IA32_KERNEL_GS_BASE           0xC0000102
#define MSR_IA32_SYSENTER_CS              0x174
#define MSR_IA32_SYSENTER_ESP             0x175
#define MSR_IA32_SYSENTER_EIP             0x176

#define MSR_IA32_PAT                      0x277
#define MSR_IA32_MTRRCAP                  0x0FE
#define MSR_IA32_MTRR_PHYSBASE(n)         (0x200 + 2 * (n))
#define MSR_IA32_MTRR_PHYSMASK(n)         (0x201 + 2 * (n))
#define MSR_IA32_MTRR_FIX64K_00000        0x250
#define MSR_IA32_MTRR_FIX16K_80000        0x258
#define MSR_IA32_MTRR_FIX16K_A0000        0x259
#define MSR_IA32_MTRR_FIX4K_C0000         0x268
#define MSR_IA32_MTRR_FIX4K_C8000         0x269
#define MSR_IA32_MTRR_FIX4K_D0000         0x26A
#define MSR_IA32_MTRR_FIX4K_D8000         0x26B
#define MSR_IA32_MTRR_FIX4K_E0000         0x26C
#define MSR_IA32_MTRR_FIX4K_E8000         0x26D
#define MSR_IA32_MTRR_FIX4K_F0000         0x26E
#define MSR_IA32_MTRR_FIX4K_F8000         0x26F
#define MSR_IA32_MTRR_DEF_TYPE            0x2FF

#define MSR_IA32_PERF_STATUS              0x198
#define MSR_IA32_PERF_CTL                 0x199
#define MSR_IA32_CLOCK_MODULATION         0x19A
#define MSR_IA32_THERM_INTERRUPT          0x19B
#define MSR_IA32_THERM_STATUS             0x19C
#define MSR_IA32_MISC_ENABLE              0x1A0
#define MSR_IA32_ENERGY_PERF_BIAS         0x1B0
#define MSR_IA32_PACKAGE_THERM_STATUS     0x1B1
#define MSR_IA32_PACKAGE_THERM_INTERRUPT  0x1B2
#define MSR_IA32_PM_ENABLE                0x770
#define MSR_IA32_HWP_CAPABILITIES         0x771
#define MSR_IA32_HWP_REQUEST_PKG          0x772
#define MSR_IA32_HWP_INTERRUPT            0x773
#define MSR_IA32_HWP_REQUEST              0x774
#define MSR_IA32_HWP_STATUS               0x777
#define MSR_IA32_HW_FEEDBACK_PTR          0x17D0
#define MSR_IA32_HW_FEEDBACK_CONFIG       0x17D1
#define MSR_IA32_UMWAIT_CONTROL           0x0E1

#define MSR_IA32_SPEC_CTRL                0x048
#define MSR_IA32_PRED_CMD                 0x049
#define MSR_IA32_FLUSH_CMD                0x10B
#define MSR_IA32_TSX_CTRL                 0x122
#define MSR_IA32_MCU_OPT_CTRL             0x123

#define MSR_IA32_U_CET                    0x6A0
#define MSR_IA32_S_CET                    0x6A2
#define MSR_IA32_PL0_SSP                  0x6A4
#define MSR_IA32_PL1_SSP                  0x6A5
#define MSR_IA32_PL2_SSP                  0x6A6
#define MSR_IA32_PL3_SSP                  0x6A7
#define MSR_IA32_INTERRUPT_SSP_TABLE_ADDR 0x6A8

#define MSR_IA32_FRED_RSP0                0x1CC
#define MSR_IA32_FRED_RSP1                0x1CD
#define MSR_IA32_FRED_RSP2                0x1CE
#define MSR_IA32_FRED_RSP3                0x1CF
#define MSR_IA32_FRED_STKLVLS             0x1D0
#define MSR_IA32_FRED_SSP1                0x1D1
#define MSR_IA32_FRED_SSP2                0x1D2
#define MSR_IA32_FRED_SSP3                0x1D3
#define MSR_IA32_FRED_CONFIG              0x1D4

#define MSR_IA32_XSS                      0xDA0
#define MSR_IA32_XFD                      0x1C4
#define MSR_IA32_XFD_ERR                  0x1C5

#define MSR_IA32_MCG_CAP                  0x179
#define MSR_IA32_MCG_STATUS               0x17A
#define MSR_IA32_MCG_CTL                  0x17B
#define MSR_IA32_MCG_EXT_CTL              0x4D0
#define MSR_IA32_MC_CTL(n)                (0x400 + 4 * (n))
#define MSR_IA32_MC_STATUS(n)             (0x401 + 4 * (n))
#define MSR_IA32_MC_ADDR(n)               (0x402 + 4 * (n))
#define MSR_IA32_MC_MISC(n)               (0x403 + 4 * (n))
#define MSR_IA32_MC_CTL2(n)               (0x280 + (n))

#define MSR_IA32_DEBUGCTL                 0x1D9

#define MSR_IA32_PMC(n)                   (0x0C1 + (n))
#define MSR_IA32_PERFEVTSEL(n)            (0x186 + (n))
#define MSR_IA32_A_PMC(n)                 (0x4C1 + (n))
#define MSR_IA32_FIXED_CTR(n)             (0x309 + (n))
#define MSR_IA32_FIXED_CTR_CTRL           0x38D
#define MSR_IA32_PERF_CAPABILITIES        0x345
#define MSR_IA32_PERF_GLOBAL_STATUS       0x38E
#define MSR_IA32_PERF_GLOBAL_CTRL         0x38F
#define MSR_IA32_PERF_GLOBAL_OVF_CTRL     0x390
#define MSR_IA32_DS_AREA                  0x600

#define MSR_IA32_RTIT_OUTPUT_BASE         0x560
#define MSR_IA32_RTIT_CTL                 0x570
#define MSR_IA32_RTIT_STATUS              0x571
#define MSR_IA32_RTIT_CR3_MATCH           0x572
#define MSR_IA32_RTIT_ADDR_A(n)           (0x580 + 2 * (n))
#define MSR_IA32_RTIT_ADDR_B(n)           (0x581 + 2 * (n))

#define MSR_IA32_QM_EVTSEL                0xC8D
#define MSR_IA32_QM_CTR                   0xC8E
#define MSR_IA32_PQR_ASSOC                0xC8F
#define MSR_IA32_L3_QOS_CFG               0xC81
#define MSR_IA32_L2_QOS_CFG               0xC82
#define MSR_IA32_L3_MASK(n)               (0xC90 + (n))
#define MSR_IA32_L2_MASK(n)               (0xD10 + (n))

#define MSR_IA32_SMM_MONITOR_CTL          0x09B
#define MSR_IA32_SMBASE                   0x09E
#define MSR_IA32_PASID                    0xD93
#define MSR_IA32_BNDCFGS                  0xD90

#define MSR_IA32_VMX_BASIC                0x480
#define MSR_IA32_VMX_PINBASED_CTLS        0x481
#define MSR_IA32_VMX_PROCBASED_CTLS       0x482
#define MSR_IA32_VMX_EXIT_CTLS            0x483
#define MSR_IA32_VMX_ENTRY_CTLS           0x484
#define MSR_IA32_VMX_MISC                 0x485
#define MSR_IA32_VMX_CR0_FIXED0           0x486
#define MSR_IA32_VMX_CR0_FIXED1           0x487
#define MSR_IA32_VMX_CR4_FIXED0           0x488
#define MSR_IA32_VMX_CR4_FIXED1           0x489
#define MSR_IA32_VMX_VMCS_ENUM            0x48A
#define MSR_IA32_VMX_PROCBASED_CTLS2      0x48B
#define MSR_IA32_VMX_EPT_VPID_CAP         0x48C
#define MSR_IA32_VMX_TRUE_PINBASED_CTLS   0x48D
#define MSR_IA32_VMX_TRUE_PROCBASED_CTLS  0x48E
#define MSR_IA32_VMX_TRUE_EXIT_CTLS       0x48F
#define MSR_IA32_VMX_TRUE_ENTRY_CTLS      0x490
#define MSR_IA32_VMX_VMFUNC               0x491
#define MSR_IA32_VMX_PROCBASED_CTLS3      0x492

#define MSR_IA32_SGXLEPUBKEYHASH(n)       (0x08C + (n))