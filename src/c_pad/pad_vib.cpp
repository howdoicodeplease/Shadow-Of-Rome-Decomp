#ifndef RECOVERED_C_PAD_PAD_VIB_CPP
#define RECOVERED_C_PAD_PAD_VIB_CPP

// Recovered from c_pad.cpp: classPAD::pad_vib at 0x12d650, 396 bytes.
// Services the two vibration lists of PAD_WORK::Vib (+0x38):
//   - only when PAD_INFO::Ability (+8) has bit 1 and Input_attr (+0xc) does not
//   - profile_data (0x4b1b80) = 3
//   - for each of the eight List_small (+6) entries with Be_flag set:
//     decrement Timer (+6); at zero clear Be_flag; Value (+2) += Add (+4);
//     remember the largest Value in `max`
//   - calc_data[0] (0x4b1b84) = max >> 8, then the same pass over
//     List_large (+0x46) writes calc_data[1]
//   - for the primary pad (Virtual_pad_no == 0) shift vib_now (0x4b1b90) into
//     vib_old (0x4b1b98), load the new calc_data, and if vib_old[0] differs
//     from vib_now[0] zero calc_data[1]; copy calc_data into vib_data
//     (0x4b1b88) and call the actuator writer at 0x275d48 with the pad's
//     socket pair.
//
// The locals must be created in this order: the *pointer* p first, then
// max, then i.  Declaring max/i before p rotates three loop temporaries
// (32-45 differing words); pointer-first gives retail's p=t1, max=t0, i=a3.
// The loop must increment the pointer in the for-increment expression with a
// separate integer counter, and the Value/Add update must be followed by a
// reload of Value so the second lhu is emitted.  All five statics are
// gp-relative at 0x4b1b80..0x4b1b98 and need --gp 0x4b8a70.

class PAD_VIB_LIST {
public:
    unsigned char Be_flag;
    unsigned char padding;
    unsigned short Value;
    unsigned short Add;
    unsigned short Timer;
};

class PAD_VIB {
public:
    unsigned char Value[6];
    PAD_VIB_LIST List_small[8];
    PAD_VIB_LIST List_large[8];
};

class PAD_DATA {
public:
    unsigned int On;
    unsigned int Old;
    unsigned int Trg;
    unsigned int Chg;
    unsigned int Rep;
    unsigned char Rx, Ry, Lx, Ly, Lr, Ll, Lu, Ld;
    unsigned char Ru, Rr, Rd, Rl, L1, R1, L2, R2;
};

class PAD_CUSTOM {
public:
    unsigned int On;
    unsigned int Old;
    unsigned int Trg;
    unsigned int Rep;
    unsigned int Chg;
};

class PAD_INFO {
public:
    unsigned char Be_flag;
    unsigned char Id;
    unsigned char Connect;
    unsigned char Rno;
    unsigned char Analog_free;
    unsigned char Analog_cross_free;
    unsigned char Press_free;
    signed char Virtual_pad_no;
    unsigned int Ability;
    unsigned int Input_attr;
    int Kind;
    int Socket_no;
    int State;
};

class PAD_WORK {
public:
    PAD_INFO Info;
    unsigned char Repeat[0x1c];
    PAD_VIB Vib;
    unsigned char pad[0xc0 - (0x38 + 0x86)];
    PAD_DATA Data;
    PAD_CUSTOM Custom;
};

class classPAD {
public:
    void pad_vib(PAD_WORK *pPad_work);
};

extern unsigned char profile_data __attribute__((section(".sdata")));
extern unsigned char calc_data[2] __attribute__((section(".sdata")));
extern unsigned char vib_data[6] __attribute__((section(".sdata")));
extern unsigned char vib_now[6] __attribute__((section(".sdata")));
extern unsigned char vib_old[6] __attribute__((section(".sdata")));

extern "C" void ext_00275d48(int, int, unsigned char *);

void classPAD::pad_vib(PAD_WORK *pPad_work)
{
    PAD_VIB *pVib = &pPad_work->Vib;
    if ((pPad_work->Info.Ability & 2) == 0)
        return;
    if (pPad_work->Info.Input_attr & 2)
        return;
    PAD_VIB_LIST *p = pVib->List_small;
    unsigned short max;
    int i;
    profile_data = 3;
    max = 0;
    for (i = 0; i < 8; i++, p++) {
        if (p->Be_flag != 0) {
            p->Timer--;
            if (p->Timer == 0)
                p->Be_flag = 0;
            p->Value += p->Add;
            if (max < p->Value)
                max = p->Value;
        }
    }
    calc_data[0] = max >> 8;
    max = 0;
    p = pVib->List_large;
    for (i = 0; i < 8; i++, p++) {
        if (p->Be_flag != 0) {
            p->Timer--;
            if (p->Timer == 0)
                p->Be_flag = 0;
            p->Value += p->Add;
            if (max < p->Value)
                max = p->Value;
        }
    }
    calc_data[1] = max >> 8;
    if (pPad_work->Info.Virtual_pad_no != 0)
        return;
    vib_old[0] = vib_now[0];
    vib_old[1] = vib_now[1];
    vib_now[0] = calc_data[0];
    vib_now[1] = calc_data[1];
    if (vib_old[0] != vib_now[0])
        calc_data[1] = 0;
    vib_data[0] = calc_data[0];
    vib_data[1] = calc_data[1];
    ext_00275d48(pPad_work->Info.Socket_no >> 2,
                 pPad_work->Info.Socket_no & 3, vib_data);
}

#endif
