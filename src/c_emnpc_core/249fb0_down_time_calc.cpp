// down_time_calc  0x249fb0  (80 B)  from c_emnpc_core.cpp
// classEMNPC_CORE::down_time_calc.  Scales a signed short time by a byte from
// the gp-relative table at 0x4b1abc, indexed by the absolute global byte at
// 0x4be304, then divides by 100 and truncates back to short.
//
//   return (short)((time * DAT_004b1abc[DAT_004be304]) / 100);
//
// The table is in .sdata and must be built with --gp 0x4b8a70; the index byte
// at 0x4be304 is an absolute lui/lbu.  The division by 100 is the
// 0x51eb851f magic with sra 5.  Verified byte-exact.

extern unsigned char DAT_004be304;
extern unsigned char DAT_004b1abc[] __attribute__((section(".sdata")));

class classEMNPC_CORE {
public:
    short down_time_calc(short time);
};

short classEMNPC_CORE::down_time_calc(short time)
{
    return (short)((time * DAT_004b1abc[DAT_004be304]) / 100);
}
