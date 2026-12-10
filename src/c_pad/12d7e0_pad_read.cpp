// Recovered from c_pad.cpp: pad_read at 0x12d7e0, 1368 bytes.
// pad_read: inline data_clear/info_reset/repeat_set/vib_init, sdata globals, pointer local for virtual pad

// Recovered from c_pad.cpp: pad_read at 0x12d7e0, 1368 bytes.
// classPAD::pad_read: per-pad connection state machine (mode query, press mode, actuator setup) then the data readers

#ifndef RECOVERED_PAD_READ_CPP
#define RECOVERED_PAD_READ_CPP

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

extern "C" {
int FUN_002756e8(int, int);                 // scePadGetState
int FUN_00275b58(int, int, int, int);       // scePadInfoMode
int FUN_00275c90(int, int, int, int);       // scePadSetMainMode
int FUN_00275e08(int, int, unsigned char *); // scePadSetActAlign
int FUN_00275890(int, int);                 // scePadGetReqState
int FUN_00276048(int, int);                 // scePadInfoPressMode
int FUN_002760a8(int, int);                 // scePadEnterPressMode
void *FUN_00125d58(void *, int, unsigned int);
}

extern int DAT_004232b8;
extern int DAT_004232bc;
extern int DAT_004232c0;
extern unsigned short DAT_004b0a80 __attribute__((section(".sdata")));
extern unsigned short DAT_004b0a82 __attribute__((section(".sdata")));
extern unsigned short DAT_004b0a84 __attribute__((section(".sdata")));
extern unsigned short DAT_004b0a88 __attribute__((section(".sdata")));
extern unsigned char DAT_004b0a90[] __attribute__((section(".sdata")));

class classPAD {
public:
    unsigned char mPad_dma_buff[0x500];
    PAD_WORK mPad_work[5];
    VIRTUAL_PAD_WORK mPad_work_virtual[16];

    void pad_read(PAD_WORK *pPad_work);
    void data_read(PAD_WORK *pPad_work);
    void repeat_read(PAD_WORK *pPad_work);
    void custom_read(PAD_WORK *pPad_work);

    void data_clear(PAD_WORK *pPad_work)
    {
        FUN_00125d58(&pPad_work->Data, 0, 36);
        FUN_00125d58(&pPad_work->Custom, 0, 20);
        pPad_work->Data.Rx = 128;
        pPad_work->Data.Ry = 128;
        pPad_work->Data.Lx = 128;
        pPad_work->Data.Ly = 128;
    }
    void info_reset(PAD_WORK *pPad_work)
    {
        data_clear(pPad_work);
        pPad_work->Info.Rno = 1;
        pPad_work->Info.Kind = 0;
        pPad_work->Info.Ability = 0;
    }
    void repeat_set(int pad_no, unsigned char start, unsigned char next)
    {
        PAD_REPEAT *pRep = &mPad_work[pad_no].Repeat;

        pRep->Start = pRep->Start_old = start;
        pRep->Next = pRep->Next_old = next;
        FUN_00125d58(pRep->Timer, pRep->Start, 24);
    }
    void vib_init(int virtual_pad_no)
    {
        VIRTUAL_PAD_WORK *pVirtual = &mPad_work_virtual[virtual_pad_no];
        int pad_no = pVirtual->Original_pad_no;

        FUN_00125d58(mPad_work[pad_no].Vib, 0, 134);
        FUN_00275e08(pad_no >> 2, pad_no & 3, DAT_004b0a90);
    }
};

void classPAD::pad_read(PAD_WORK *pPad_work)
{
    int socket_no;
    int state;
    int id0;
    int id1;
    int port;
    int slot;
    int req_state;
    int cnt;

    socket_no = pPad_work->Info.Socket_no;
    port = socket_no >> 2;
    slot = socket_no & 3;
    state = FUN_002756e8(port, slot);
    pPad_work->Info.State = state;
    if (state != 2 && state != 6) {
        if (state == 0) {
            pPad_work->Info.Rno = 0;
        }
        data_clear(pPad_work);
        return;
    }
    if ((id0 = FUN_00275b58(port, slot, 1, 0)) != 0) {
        id1 = FUN_00275b58(port, slot, 2, 0);
        if (id1 > 0) {
            id0 = id1;
        }
    }
    switch (pPad_work->Info.Rno) {
    case 0:
        info_reset(pPad_work);
        pPad_work->Info.Connect = 1;
    case 1:
        if (id0 == 7) {
            pPad_work->Info.Rno = 2;
            repeat_set(socket_no, 30, 4);
            vib_init(socket_no);
        } else if (id0 == 4) {
            if (pPad_work->Info.Connect != 0) {
                if (state == 6) {
                    cnt = FUN_00275b58(port, slot, 4, -1);
                    while (cnt-- > 0) {
                        if (FUN_00275b58(port, slot, 4, cnt) == 7) {
                            FUN_00275c90(port, slot, cnt, 3);
                            break;
                        }
                    }
                    pPad_work->Info.Rno = 5;
                    pPad_work->Info.Connect = 1;
                }
            } else {
                pPad_work->Info.Rno = 4;
                pPad_work->Info.Kind = DAT_004232c0;
                pPad_work->Info.Ability = DAT_004b0a84;
            }
        } else {
            data_clear(pPad_work);
        }
        break;
    case 2:
        if (id0 == 4) {
            info_reset(pPad_work);
        } else if (FUN_00275890(port, slot) == 0) {
            if (FUN_00276048(port, slot) == 1) {
                FUN_002760a8(port, slot);
                pPad_work->Info.Rno = 3;
            } else {
                pPad_work->Info.Rno = 4;
                pPad_work->Info.Kind = DAT_004232bc;
                pPad_work->Info.Ability = DAT_004b0a82;
            }
        }
        break;
    case 3:
        if (id0 == 4) {
            info_reset(pPad_work);
        } else {
            req_state = FUN_00275890(port, slot);
            if (req_state == 0) {
                pPad_work->Info.Rno = 4;
                pPad_work->Info.Kind = DAT_004232b8;
                pPad_work->Info.Ability = DAT_004b0a80 | DAT_004b0a88;
            } else if (req_state == 1) {
                pPad_work->Info.Rno = 4;
                pPad_work->Info.Kind = DAT_004232bc;
                pPad_work->Info.Ability = DAT_004b0a82;
            }
        }
        break;
    case 4:
        if (pPad_work->Info.Id != id0) {
            info_reset(pPad_work);
        } else {
            data_read(pPad_work);
            repeat_read(pPad_work);
            custom_read(pPad_work);
        }
        break;
    case 5:
        req_state = FUN_00275890(port, slot);
        if (req_state == 0) {
            pPad_work->Info.Rno = 2;
            pPad_work->Info.Kind = DAT_004232b8;
            pPad_work->Info.Ability = DAT_004b0a80;
        } else if (req_state == 1) {
            pPad_work->Info.Rno = 4;
            pPad_work->Info.Kind = DAT_004232c0;
            pPad_work->Info.Ability = DAT_004b0a84;
        }
        break;
    }
    pPad_work->Info.Id = id0;
}

#endif
