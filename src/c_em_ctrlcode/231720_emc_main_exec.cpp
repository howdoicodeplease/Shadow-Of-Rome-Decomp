#ifndef RECOVERED_C_EM_CTRLCODE_EMC_MAIN_EXEC_CPP
#define RECOVERED_C_EM_CTRLCODE_EMC_MAIN_EXEC_CPP

// Recovered from c_em_ctrlcode.cpp: classEM_CTRLCODE::emc_main_exec at
// 0x231720, 172 bytes.  Adds the per-frame deltas m628/m62a into m624/m626,
// clears m5cb (+0x5cb), and runs up to 256 iterations of
// ext_00231510(this, m5c8): the first call passes 0 when m63b (+0x63b) is
// clear (otherwise m25 (+0x25) is cleared), and every later call passes the
// short m5c8 (+0x5c8).  A result other than 2 clears m63b and returns that
// status; exhausting the loop clears m63b and returns -1.
//
// loop_cnt = 256 is scheduled into the first bnez delay; keeping the while
// countdown (`while (loop_cnt != 0)` with `loop_cnt--`) reproduces retail's
// bnez loop and the -1 tail.

class classEM_CTRLCODE {
public:
    char pad0[0x25];
    unsigned char m25;
    char pad1[0x5c8 - 0x26];
    short m5c8;
    char pad2[0x5cb - 0x5ca];
    unsigned char m5cb;
    char pad3[0x624 - 0x5cc];
    short m624;
    short m626;
    short m628;
    short m62a;
    char pad4[0x63b - 0x62c];
    signed char m63b;

    int emc_main_exec();
};

extern "C" int ext_00231510(classEM_CTRLCODE *, int);

int classEM_CTRLCODE::emc_main_exec()
{
    int loop_cnt = 256;
    int end_status;

    m624 += m628;
    m626 += m62a;
    m5cb = 0;
    if (m63b == 0) {
        ext_00231510(this, 0);
    } else {
        m25 = 0;
    }
    while (loop_cnt != 0) {
        end_status = ext_00231510(this, m5c8);
        if (end_status != 2) {
            m63b = 0;
            return end_status;
        }
        loop_cnt--;
    }
    m63b = 0;
    return -1;
}

#endif
