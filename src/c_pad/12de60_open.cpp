// Recovered from c_pad.cpp: open at 0x12de60, 428 bytes.
// printf(fmt, no): arg copy a1=a1 vanishes but keeps a1 live

#ifndef RECOVERED_OPEN_CPP
#define RECOVERED_OPEN_CPP

// classPAD::open at 0x12de60 (c_pad.cpp).

typedef __int128 u_long128;

extern "C" int ext_002752e0(int port, int slot, u_long128 *addr);              // scePadPortOpen
extern "C" int ext_00126f60(const char *, ...);                                          // printf
extern "C" void ext_00125d58(void *, int, unsigned int);                       // memset
extern "C" int ext_00275e08(int port, int slot, unsigned char *data);          // scePadSetActAlign
extern char DAT_00498ad0[];
extern unsigned char DAT_004b0a90[] __attribute__((section(".sdata")));

struct scePad2SocketParam {
    int flag;
    int port;
    int slot;
    int reserved[5];
};

class PAD_INFO {
public:
    unsigned char Open;
    unsigned char m1;
    unsigned char m2;
    unsigned char m3;
    unsigned char m4;
    unsigned char m5;
    unsigned char m6;
    unsigned char Virtual_pad_no;
    unsigned int m8;
    unsigned int Input_attr;
    unsigned int m10;
    int No;
    unsigned int m18;
};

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
    u_long128 mPad_dma_buff[5][16];
    PAD_WORK mPad_work[5];
    VIRTUAL_PAD_WORK mPad_work_virtual[16];

    unsigned char open(int no, int virtual_pad_no, unsigned int input_attr);
    void repeat_set(int no, unsigned char start, unsigned char next)
    {
        PAD_REPEAT *pRep = &mPad_work[no].Repeat;
        pRep->Start_old = start;
        pRep->Start = start;
        pRep->Next_old = next;
        pRep->Next = next;
        ext_00125d58(pRep->Timer, pRep->Start, 24);
    }
    void vib_init(int no)
    {
        VIRTUAL_PAD_WORK *pv = &mPad_work_virtual[no];
        int org = pv->Original_pad_no;
        ext_00125d58(mPad_work[org].Vib, 0, 134);
        ext_00275e08(org >> 2, org & 3, DAT_004b0a90);
    }
};

unsigned char classPAD::open(int no, int virtual_pad_no, unsigned int input_attr)
{
    PAD_WORK *pPad_work = &mPad_work[no];
    scePad2SocketParam socket_param = {2};

    if (mPad_work[no].Info.Open) {
        ext_00126f60(DAT_00498ad0, no);
        return 0;
    }
    socket_param.port = no >> 2;
    socket_param.slot = no & 3;
    ext_002752e0(socket_param.port, socket_param.slot, mPad_dma_buff[no]);
    pPad_work->Info.m3 = 0;
    pPad_work->Info.Open = 1;
    pPad_work->Info.m1 = 0;
    pPad_work->Info.Input_attr = input_attr;
    pPad_work->Info.No = no;
    pPad_work->Info.m4 = 40;
    pPad_work->Info.m5 = 80;
    pPad_work->Info.m6 = 8;
    pPad_work->Info.Virtual_pad_no = virtual_pad_no;
    ext_00125d58(&pPad_work->Data, 0, 36);
    ext_00125d58(&pPad_work->Custom, 0, 20);
    pPad_work->Data.Rx = 128;
    pPad_work->Data.Ry = 128;
    pPad_work->Data.Lx = 128;
    pPad_work->Data.Ly = 128;
    repeat_set(no, 30, 4);
    vib_init(no);
    return 1;
}

#endif
