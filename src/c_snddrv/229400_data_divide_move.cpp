// Recovered from c_snddrv.cpp: data_divide_move at 0x229400, 912 bytes.
// divided sound upload; two in-class inline setters (trans_iop_set/trans_spu_set) make the loads come before the stores

// classSNDDRV::data_divide_move  0x229400  (912 bytes)
// Steps the divided upload of the current sound data slot.  Type 1 copies
// the data, sends it to IOP memory and starts the SPU transfer; type 2
// does the same in pieces, advancing the SPU address block by block.  After
// each SPU block the driver is told to load the bank.

#ifndef RECOVERED_DATA_DIVIDE_MOVE_CPP
#define RECOVERED_DATA_DIVIDE_MOVE_CPP

struct SLOT_MANAGER {
    unsigned char _pad_0[8];
    unsigned int m8;                // +0x8
    unsigned int mC;                // +0xc
    unsigned int m10;               // +0x10
    unsigned int m14;               // +0x14
    unsigned int m18;               // +0x18
    unsigned char _pad_1c[3];
    signed char m1f;                // +0x1f
    unsigned char mType;            // +0x20
    unsigned char _pad_21[3];
    unsigned int m24;               // +0x24
    unsigned int m28;               // +0x28
    unsigned int m2c;               // +0x2c
    unsigned int m30;               // +0x30
    unsigned int m34;               // +0x34
};

struct SND_LOAD_CMD {
    char mName[128];
    unsigned int m80;
    unsigned int m84;
    unsigned int m88;
    unsigned int m8c;
    unsigned int m90;
    unsigned int m94;
    unsigned int m98;
};

class classSNDDRV {
public:
    unsigned char _pad_0[0x3175];
    unsigned char mDivide_rno;      // +0x3175
    unsigned char mDivide_cnt;      // +0x3176
    unsigned char _pad_3177[5];
    unsigned int m317c;             // +0x317c
    unsigned int m3180;             // +0x3180
    unsigned char _pad_3184[0x3198 - 0x3184];
    unsigned int m3198;             // +0x3198
    unsigned int m319c;             // +0x319c
    unsigned int mTrans_data_size;  // +0x31a0
    unsigned int mTrans_sendAddr;   // +0x31a4
    unsigned int mTrans_spuAddr;    // +0x31a8
    unsigned int mpTrans_buff;      // +0x31ac
    unsigned char _pad_31b0[8];
    unsigned int m31b8;             // +0x31b8
    unsigned char _pad_31bc[4];
    int mDivide_id;                 // +0x31c0
    unsigned char _pad_31c4[0x31d4 - 0x31c4];
    unsigned int tensou_rno;        // +0x31d4
    int data_divide_move(void);
    void trans_iop_set(unsigned int buff, unsigned int send, unsigned int size)
    {
        mpTrans_buff = buff;
        mTrans_sendAddr = send;
        mTrans_data_size = size;
        tensou_rno = 0;
    }
    void trans_spu_set(unsigned int buff, unsigned int send, unsigned int size, unsigned int spu)
    {
        mpTrans_buff = buff;
        mTrans_sendAddr = send;
        mTrans_data_size = size;
        mTrans_spuAddr = spu;
        tensou_rno = 0;
    }
    int sdTransToIOP_move(void);
    int sdTransToIOPSPU_move(void);
};

extern SLOT_MANAGER *DAT_004b1cac __attribute__((section(".sdata")));
extern SND_LOAD_CMD DAT_004c8c00;
extern char DAT_0049f258[];
extern char DAT_0049f270[];

extern "C" void FUN_00125ba0(unsigned int, unsigned int, unsigned int);
extern "C" void FUN_00127190(char *, char *);
extern "C" int *CpCall_IOPSndDriver_3(int, void *);

int classSNDDRV::data_divide_move(void)
{
    int Id = mDivide_id;

    if (Id == -1)
        return 0;
    DAT_004b1cac = (SLOT_MANAGER *)((unsigned char *)this + Id * 72);
    switch (DAT_004b1cac->mType) {
    case 0:
        return 1;
    case 1:
        switch (mDivide_rno) {
        case 0:
            FUN_00125ba0(DAT_004b1cac->m8, DAT_004b1cac->m10, DAT_004b1cac->mC);
            trans_iop_set(DAT_004b1cac->m14, DAT_004b1cac->m28, DAT_004b1cac->m2c);
            mDivide_rno++;
            return -1;
        case 1:
            if (sdTransToIOP_move() == 1) {
                trans_spu_set(DAT_004b1cac->m18, m3198, DAT_004b1cac->m34, DAT_004b1cac->m30);
                mDivide_rno++;
            }
            return 1;
        case 2:
            if (sdTransToIOPSPU_move() == 1) {
                DAT_004b1cac->m24 = (DAT_004b1cac->m34 >> 8) + ((DAT_004b1cac->m34 & 0xff) != 0);
                FUN_00127190(DAT_004c8c00.mName, DAT_0049f258);
                DAT_004c8c00.m80 = DAT_004b1cac->m28;
                DAT_004c8c00.m84 = m31b8;
                DAT_004c8c00.m88 = DAT_004b1cac->m30;
                DAT_004c8c00.m8c = 0;
                DAT_004c8c00.m90 = DAT_004b1cac->m8;
                DAT_004c8c00.m98 = m319c;
                CpCall_IOPSndDriver_3(DAT_004b1cac->m1f | 0x90000, &DAT_004c8c00);
                break;
            }
            return 1;
        }
        break;
    case 2:
        switch (mDivide_rno) {
        case 0:
            FUN_00125ba0(DAT_004b1cac->m8, DAT_004b1cac->m10, DAT_004b1cac->mC);
            trans_iop_set(DAT_004b1cac->m14, DAT_004b1cac->m28, DAT_004b1cac->m2c);
            mDivide_rno++;
            return -1;
        case 1:
            if (sdTransToIOP_move() == 1) {
                trans_spu_set(DAT_004b1cac->m18, m3198, DAT_004b1cac->m34, DAT_004b1cac->m30);
                mDivide_rno++;
            }
            return 1;
        case 2:
            if (sdTransToIOPSPU_move() == 1) {
                m3180 += DAT_004b1cac->m24 << 8;
                m317c -= DAT_004b1cac->m24;
                mDivide_cnt++;
                FUN_00127190(DAT_004c8c00.mName, DAT_0049f270);
                DAT_004c8c00.m80 = DAT_004b1cac->m28;
                DAT_004c8c00.m84 = m31b8;
                DAT_004c8c00.m88 = DAT_004b1cac->m30;
                DAT_004c8c00.m8c = 0;
                DAT_004c8c00.m90 = DAT_004b1cac->m8;
                DAT_004c8c00.m98 = m319c;
                CpCall_IOPSndDriver_3(DAT_004b1cac->m1f | 0x90000, &DAT_004c8c00);
                break;
            }
            return 1;
        }
        break;
    }
    return 0;
}

#endif
