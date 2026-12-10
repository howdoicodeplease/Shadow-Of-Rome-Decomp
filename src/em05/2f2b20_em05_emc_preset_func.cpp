#ifndef RECOVERED_C_EM05_EMC_PRESET_FUNC_CPP
#define RECOVERED_C_EM05_EMC_PRESET_FUNC_CPP

// Recovered from em05.cpp: em05_emc_preset_func at 0x2f2b20, 124 bytes.
// id 0 and 128 forward to Em01_emc_preset_func(pEmc, id, arg0, arg1);
// id 240 sets bit 0x800 in the global at 0x552230.  Everything else falls
// through to return 0.
//
// The switch needs an explicit `default: break;` before the trailing
// `return 0;`: without it MWCC interleaves the shared `move v0,zero` with
// the OR block and grows the function by two words.  The forwarded call
// takes the four register arguments; the outgoing stack slots align with
// the incoming ones because the frame only holds ra.

class classEM_CTRLCODE {
};

extern unsigned int DAT_00552230;
extern "C" int Em01_preset(classEM_CTRLCODE *pEmc, int id, int arg0,
                           int arg1);

int em05_emc_preset_func(classEM_CTRLCODE *pEmc, int id, int arg0, int arg1,
                         int arg2, int arg3)
{
    switch (id) {
    case 0:
        return Em01_preset(pEmc, id, arg0, arg1);
    case 128:
        return Em01_preset(pEmc, id, arg0, arg1);
    case 240:
        DAT_00552230 |= 0x800;
        break;
    default:
        break;
    }
    return 0;
}

#endif
