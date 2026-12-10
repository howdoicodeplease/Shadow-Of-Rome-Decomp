#ifndef RECOVERED_C_EM_CTRLCODE_EMC_READ_CPP
#define RECOVERED_C_EM_CTRLCODE_EMC_READ_CPP

// Recovered from c_em_ctrlcode.cpp: classEM_CTRLCODE::emc_read at 0x231480,
// 136 bytes.  Calls 0x22e890(this) and switches on the returned status:
// case 0 processes the current EMC_THREAD_WORK (+0x5c4): when read_depth
// (+5) is non-zero it decrements a positive depth, sets status (+4) = 4 and
// returns 3; when read_depth is zero it clears status and returns 0.
// Case 1 and all other statuses return the status unchanged.
//
// The read_depth test needs a local `int depth` plus `(signed char)depth > 0`:
// that produces retail's redundant dsll32/dsra32 pair before `blez`.  Testing
// the signed-char member directly compares it without the extension and loses
// eight bytes.  The switch lists cases 0 and 1 so MWCC probes 1 then 0 and
// places the zero arm out of line.

struct EMC_THREAD_WORK {
    signed char id;
    signed char resume_flag;
    signed char mask_flag;
    char reserved[1];
    signed char status;
    signed char read_depth;
};

class classEM_CTRLCODE {
public:
    char pad0[0x5c4];
    EMC_THREAD_WORK *mpCurrent_thread;

    int emc_read();
};

extern "C" int ext_0022e890(classEM_CTRLCODE *);

int classEM_CTRLCODE::emc_read()
{
    int end_status = ext_0022e890(this);
    switch (end_status) {
    case 0: {
        int depth = mpCurrent_thread->read_depth;
        if (depth != 0) {
            if ((signed char)depth > 0)
                mpCurrent_thread->read_depth = depth - 1;
            mpCurrent_thread->status = 4;
            end_status = 3;
        } else {
            mpCurrent_thread->status = 0;
        }
        break;
    }
    case 1:
        break;
    }
    return end_status;
}

#endif
