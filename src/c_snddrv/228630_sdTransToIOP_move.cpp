// Recovered from c_snddrv.cpp: sdTransToIOP_move at 0x228630, 280 bytes.
// small thread: sdTransToIOP_move

#ifndef RECOVERED_SDTRANSTOIOP_MOVE_CPP
#define RECOVERED_SDTRANSTOIOP_MOVE_CPP

// classSNDDRV::sdTransToIOP_move  0x228630  (280 bytes)  from c_snddrv.cpp
// One step of a sound data upload to the IOP: queue the next block (at
// most 16 KB) by SIF DMA, then once it is finished advance the source and
// destination. Returns 1 after the last block has arrived, else 0.

struct sceSifDmaData {
    unsigned int data;
    unsigned int addr;
    unsigned int size;
    unsigned int mode;
};

extern "C" void FlushCache(int);
extern "C" unsigned int sceSifSetDma(sceSifDmaData *, int);
extern "C" int sceSifDmaStat(unsigned int);

class classSNDDRV {
public:
    unsigned char _pad_0[0xd80];
    sceSifDmaData mDma; // +0xd80
    unsigned char _pad_d90[0x31a0 - 0xd90];
    unsigned int mTrans_data_size; // +0x31a0
    unsigned int mTrans_sendAddr; // +0x31a4
    unsigned char _pad_31a8[4];
    unsigned int mpTrans_buff; // +0x31ac
    unsigned char _pad_31b0[0x31d4 - 0x31b0];
    unsigned int tensou_rno; // +0x31d4
    unsigned int did; // +0x31d8
    unsigned int end_flg; // +0x31dc
    unsigned int move_size; // +0x31e0
    int sdTransToIOP_move(void);
};

int classSNDDRV::sdTransToIOP_move(void)
{
    switch (tensou_rno) {
    case 0:
        if (mTrans_data_size <= 0x4000) {
            move_size = mTrans_data_size;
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
        mpTrans_buff += move_size;
        mTrans_sendAddr += move_size;
        tensou_rno = 0;
        return end_flg;
    }
    return 0;
}

#endif
