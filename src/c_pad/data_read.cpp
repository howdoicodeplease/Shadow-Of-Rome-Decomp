#ifndef RECOVERED_C_PAD_DATA_READ_CPP
#define RECOVERED_C_PAD_DATA_READ_CPP

// Recovered from c_pad.cpp: classPAD::data_read at 0x12d3c0, 652 bytes.
// Reads one 256-byte raw pad frame through the libpad reader at 0x275630
// (socket_no >> 2, socket_no & 3) and unpacks it into PAD_DATA:
//   - on = big-endian 16-bit word at rdata[2..3], complemented (^0xffff)
//   - when Ability bit 0 is set and Input_attr bit 0 is clear, rdata[4..7]
//     become Rx/Ry/Lx/Ly and each axis outside 128 +/- Analog_cross_free
//     sets a direction bit in the upper half of `on` (0x01000000..0x00080000)
//   - otherwise the four analog bytes are centred at 0x80
//   - when Ability bit 2 is set and Input_attr bit 2 is clear, rdata[8..19]
//     become Lr..R2; otherwise those twelve bytes are zeroed
//   - finally On/Old/Trg/Chg are updated from `on` and the previous On
// On a failed/empty read (return <= 0) Data and Custom are memset and the
// analog centres seeded, then the function returns without touching the
// button words.
//
// The dead-zone comparisons must keep both `128 - Analog_cross_free` and
// `Analog_cross_free + 128` as inline expressions.  MWCC then CSEs the
// subtraction before the first test (a3) while rematerialising the addition
// into each branch delay slot (t0 is the loaded byte); naming either value
// as a local swaps t0/a3 and costs 10 words.  The early-return stores go
// through pPad_work->Data rather than the pData local so they stay
// s1-relative (0xd4..0xd7).  The raw word must be `(rdata[3] << 8) |
// rdata[2]` for the a2/a0 pair.  The button scan uses 12 explicit byte
// copies because retail emits lbu/sb pairs rather than word moves.

class PAD_REPEAT {
public:
    unsigned char Start;
    unsigned char Next;
    unsigned char Start_old;
    unsigned char Next_old;
    unsigned char Timer[24];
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

class PAD_CUSTOM_INFO {
public:
    unsigned int Output[32];
    unsigned int Input[32];
    int Regist_num;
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
    PAD_REPEAT Repeat;
    unsigned char Vib[0xc0 - 0x38];
    PAD_DATA Data;
    PAD_CUSTOM Custom;
    PAD_CUSTOM_INFO Custom_info;
};

class VIRTUAL_PAD_WORK {
public:
    PAD_DATA Data;
    PAD_CUSTOM Custom;
    unsigned int Original_pad_no;
};

class classPAD {
public:
    unsigned char mPad_dma_buff[0x500];
    PAD_WORK mPad_work[5];
    VIRTUAL_PAD_WORK mPad_work_virtual[16];

    void data_read(PAD_WORK *pPad_work);
};

extern "C" int ext_00275630(int, int, unsigned char *);
extern "C" void ext_00125d58(void *, int, unsigned int);

void classPAD::data_read(PAD_WORK *pPad_work)
{
    PAD_DATA *pData = &pPad_work->Data;
    unsigned char rdata[256];
    int read_size;
    unsigned int on;
    unsigned int old;

    read_size = ext_00275630(pPad_work->Info.Socket_no >> 2,
                             pPad_work->Info.Socket_no & 3, rdata);
    if (read_size <= 0) {
        ext_00125d58(pData, 0, 36);
        ext_00125d58(&pPad_work->Custom, 0, 20);
        pPad_work->Data.Rx = 0x80;
        pPad_work->Data.Ry = 0x80;
        pPad_work->Data.Lx = 0x80;
        pPad_work->Data.Ly = 0x80;
        return;
    }
    on = (rdata[3] << 8) | rdata[2];
    old = pData->On;
    on ^= 0xffff;
    if ((pPad_work->Info.Ability & 1) &&
        (pPad_work->Info.Input_attr & 1) == 0) {
        pData->Rx = rdata[4];
        pData->Ry = rdata[5];
        pData->Lx = rdata[6];
        pData->Ly = rdata[7];
        if (pData->Rx < 128 - pPad_work->Info.Analog_cross_free)
            on |= 0x01000000;
        else if (pData->Rx > pPad_work->Info.Analog_cross_free + 128)
            on |= 0x00400000;
        if (pData->Ry < 128 - pPad_work->Info.Analog_cross_free)
            on |= 0x00200000;
        else if (pData->Ry > pPad_work->Info.Analog_cross_free + 128)
            on |= 0x00800000;
        if (pData->Lx < 128 - pPad_work->Info.Analog_cross_free)
            on |= 0x00100000;
        else if (pData->Lx > pPad_work->Info.Analog_cross_free + 128)
            on |= 0x00040000;
        if (pData->Ly < 128 - pPad_work->Info.Analog_cross_free)
            on |= 0x00020000;
        else if (pData->Ly > pPad_work->Info.Analog_cross_free + 128)
            on |= 0x00080000;
    } else {
        pData->Rx = 0x80;
        pData->Ry = 0x80;
        pData->Lx = 0x80;
        pData->Ly = 0x80;
    }
    if ((pPad_work->Info.Ability & 4) &&
        (pPad_work->Info.Input_attr & 4) == 0) {
        pData->Lr = rdata[8];
        pData->Ll = rdata[9];
        pData->Lu = rdata[10];
        pData->Ld = rdata[11];
        pData->Ru = rdata[12];
        pData->Rr = rdata[13];
        pData->Rd = rdata[14];
        pData->Rl = rdata[15];
        pData->L1 = rdata[16];
        pData->R1 = rdata[17];
        pData->L2 = rdata[18];
        pData->R2 = rdata[19];
    } else {
        pData->Lr = 0;
        pData->Ll = 0;
        pData->Lu = 0;
        pData->Ld = 0;
        pData->Ru = 0;
        pData->Rr = 0;
        pData->Rd = 0;
        pData->Rl = 0;
        pData->L1 = 0;
        pData->R1 = 0;
        pData->L2 = 0;
        pData->R2 = 0;
    }
    pData->Trg = on & ~old;
    pData->Chg = on ^ old;
    pData->On = on;
    pData->Old = old;
}

#endif
