// Recovered from c_snddrv.cpp: sdTransToIOPSPU_move at 0x228450, 472 bytes.
// small clean C

// classSNDDRV::sdTransToIOPSPU_move at 0x228450, 472 bytes. Recovered from c_snddrv.cpp.
// One step of a sound data upload to SPU RAM: SIF-DMA the next block (at
// most 16 KB, rounded up to 64 bytes) to the IOP, ask the IOP driver to move
// it into SPU RAM, wait for that command to finish, then advance the source
// and destination. Returns end_flg after a block lands, -1 if the IOP call
// fails, else 0.

#ifndef RECOVERED_SDTRANSTOIOPSPU_MOVE_CPP
#define RECOVERED_SDTRANSTOIOPSPU_MOVE_CPP

struct sceSifDmaData {
    unsigned int data;
    unsigned int addr;
    unsigned int size;
    unsigned int mode;
};

struct SND_SPU_TRANS {
    unsigned int m0;
    unsigned int m4;
    unsigned int iop_addr;
    unsigned int spu_addr;
    unsigned int size;
};

extern "C" void FlushCache(int);
extern "C" unsigned int sceSifSetDma(sceSifDmaData *, int);
extern "C" int sceSifDmaStat(unsigned int);
extern "C" int *CpCall_IOPSndDriver_3(int, void *);
extern "C" int *CpCall_IOPSndDriver_2(int, int);
extern "C" int CpCheckEE_IOPComEnd(int, int);

extern SND_SPU_TRANS DAT_00504900;

class classSNDDRV {
public:
    unsigned char _pad_0[0xd80];
    sceSifDmaData mDma; // +0xd80
    unsigned char _pad_d90[0x31a0 - 0xd90];
    unsigned int mTrans_data_size; // +0x31a0
    unsigned int mTrans_sendAddr; // +0x31a4
    unsigned int mTrans_spuAddr; // +0x31a8
    unsigned int mpTrans_buff; // +0x31ac
    unsigned char _pad_31b0[4];
    int *mpRet; // +0x31b4
    unsigned char _pad_31b8[0x31d4 - 0x31b8];
    unsigned int tensou_rno; // +0x31d4
    unsigned int did; // +0x31d8
    unsigned int end_flg; // +0x31dc
    unsigned int move_size; // +0x31e0
    int sdTransToIOPSPU_move(void);
};

int classSNDDRV::sdTransToIOPSPU_move(void)
{
    switch (tensou_rno) {
    case 0:
        if (mTrans_data_size <= 0x4000) {
            move_size = (mTrans_data_size + 63) & ~63;
            end_flg = 1;
        } else {
            move_size = 0x4000;
            mTrans_data_size -= 0x4000;
            end_flg = 0;
        }
        do {
            mDma.data = mpTrans_buff;
            mDma.addr = mTrans_sendAddr;
            mDma.size = move_size;
            mDma.mode = 0;
            FlushCache(0);
            did = sceSifSetDma(&mDma, 1);
        } while (did == 0);
        tensou_rno = 1;
        break;
    case 1:
        if (sceSifDmaStat(did) >= 0)
            return 0;
        DAT_00504900.iop_addr = mTrans_sendAddr;
        DAT_00504900.spu_addr = mTrans_spuAddr;
        DAT_00504900.size = move_size;
        mpRet = CpCall_IOPSndDriver_3(0x110000, &DAT_00504900);
        if (*mpRet != 0)
            return -1;
        tensou_rno = 2;
        break;
    case 2:
        if (*CpCall_IOPSndDriver_2(0x800000, 0) == 1)
            tensou_rno = 3;
        break;
    case 3:
        if (CpCheckEE_IOPComEnd(0x110000, 1))
            return 0;
        mpTrans_buff += move_size;
        mTrans_spuAddr += move_size;
        tensou_rno = 0;
        return end_flg;
    }
    return 0;
}

#endif
