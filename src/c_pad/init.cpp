#ifndef RECOVERED_C_PAD_INIT_CPP
#define RECOVERED_C_PAD_INIT_CPP

// Recovered from c_pad.cpp: classPAD::init at 0x12e010, 208 bytes.
// Calls scePadInit(0); on anything but 1 it prints the retail string at
// 0x498af0 ("\nscePadInit() failed !!!\n") and returns.  Otherwise it zeroes
// the five PAD_WORK records at +0x500 (508 bytes each) and then, for each of
// the sixteen VIRTUAL_PAD_WORK records at +0xeec (60 bytes each), zeroes the
// PAD_DATA (36 B) and PAD_CUSTOM (20 B) sub-objects and seeds the analog
// centres Rx/Ry/Lx/Ly (+0x14..+0x17) with 0x80.
//
// The error string must be referenced through the retail symbol (defsym
// DAT_00498af0); the literal 0x498af0 is lui 0x4a + addiu -0x7510, which is
// what makes the compiler fill the beq delay with the lui.  PAD_WORK is
// Info[0x1c], Repeat, Vib, Data(0xc0), Custom(0xe4), Custom_info(0xf8);
// VIRTUAL_PAD_WORK is Data, Custom at 36, Original_pad_no at 56.

extern "C" int ext_00274ed8(int);                 // scePadInit
extern "C" void ext_00126f60(void *);             // printf
extern "C" void ext_00125d58(void *, int, unsigned int);  // memset
extern char DAT_00498af0[];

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

class PAD_WORK {
public:
    unsigned char Info[0x1c];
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

    void init();
};

void classPAD::init()
{
    if (ext_00274ed8(0) != 1) {
        ext_00126f60(DAT_00498af0);
        return;
    }
    int i;
    for (i = 0; i < 5; i++)
        ext_00125d58(&mPad_work[i], 0, 508);
    for (i = 0; i < 16; i++) {
        VIRTUAL_PAD_WORK *p = &mPad_work_virtual[i];
        ext_00125d58(&p->Data, 0, 36);
        ext_00125d58(&p->Custom, 0, 20);
        p->Data.Rx = 0x80;
        p->Data.Ry = 0x80;
        p->Data.Lx = 0x80;
        p->Data.Ly = 0x80;
    }
}

#endif
