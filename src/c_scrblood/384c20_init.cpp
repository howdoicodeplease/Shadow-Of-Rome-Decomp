// Recovered from c_scrblood.cpp: init at 0x384c20, 744 bytes.
// big10 clean C

#ifndef RECOVERED_INIT_CPP
#define RECOVERED_INIT_CPP

// classSCR_BLOOD::init  0x384c20  (744 bytes)
// from c_scrblood.cpp.  Clears the smear list and builds, for both DMA
// buffers, the fixed packet header (GS register setup and the chain to the
// shared header) and the tail packet.

union QWORD { __int128 UL128; unsigned long I64[2]; unsigned int I32[4]; };

struct _SCRB_P_WK;

struct PKT_HEAD {
    unsigned char _pad_0[0x20];
    QWORD tag[19];                  // +0x20
};

class classSYSTEM {
public:
    unsigned char _pad_0[0xa];
    unsigned char mWb_id;           // +0xa
};

class classSCR_BLOOD {
public:
    unsigned char _pad_0[0x30];
    _SCRB_P_WK *pParts_top;         // +0x30
    int parts_num;                  // +0x34
    int draw_flag;                  // +0x38
    int m3c;                        // +0x3c
    int m40;                        // +0x40
    unsigned char _pad_44[0x50 - 0x44];
    QWORD buf[2][15];               // +0x50
    QWORD end[2][4];                // +0x230
    unsigned char wb;               // +0x2b0
    unsigned char m2b1;             // +0x2b1
    void init(void);
};

extern classSYSTEM DAT_004ea140;
extern PKT_HEAD DAT_004d3610[];
extern QWORD DAT_004d38f0;

void classSCR_BLOOD::init(void)
{
    QWORD *pBuf;
    QWORD *pBuf_tmp;
    int i;

    pParts_top = 0;
    parts_num = 0;
    draw_flag = 0;
    m3c = 0;
    m40 = 0;
    wb = DAT_004ea140.mWb_id;
    m2b1 = 0;
    for (i = 0; i < 2; i++) {
        pBuf = &buf[i][0];
        pBuf->I64[0] = 0x10000007;
        pBuf->I32[2] = 0x10000000;
        pBuf->I32[3] = 0x50000007;
        pBuf++;
        pBuf->I64[0] = 0x1000000000008006;
        pBuf->I64[1] = 14;
        pBuf++;
        pBuf->I64[0] = 0x404040;
        pBuf->I64[1] = 61;
        pBuf++;
        pBuf->I64[0] = 0;
        pBuf->I64[1] = 8;
        pBuf++;
        pBuf->I64[0] = 0x5320b;
        pBuf->I64[1] = 71;
        pBuf++;
        pBuf->I64[0] = 68;
        pBuf->I64[1] = 66;
        pBuf++;
        pBuf_tmp = pBuf;
        pBuf->I64[0] = 124;
        pBuf->I64[1] = 0;
        pBuf++;
        pBuf->I64[0] = 0x1310000b0;
        pBuf->I64[1] = 78;
        pBuf++;
        pBuf->I64[0] = ((unsigned long)(unsigned int)&DAT_004d3610[i].tag[0] & 0xfffffff) << 32 | 0x30000008;
        pBuf->I32[2] = 0x1000404;
        pBuf->I32[3] = 0x6c0803f0;
        pBuf++;
        pBuf->I64[0] = ((unsigned long)(unsigned int)&DAT_004d38f0 & 0xfffffff) << 32 | 0x30000004;
        pBuf->I32[2] = 0;
        pBuf->I32[3] = 0x6c040102;
        pBuf++;
        pBuf->I64[0] = 0x10000002;
        pBuf->I32[2] = 0;
        pBuf->I32[3] = 0x6c020100;
        pBuf++;
        pBuf->I64[0] = 0x3000000000008000;
        pBuf->I64[1] = 1042;
        pBuf++;
        pBuf->I64[0] = (pBuf_tmp->I64[0] & 0x7ff) << 47 | 0x3000400000008000;
        pBuf->I64[1] = 1042;
        pBuf++;
        pBuf->I64[0] = 0x10000001;
        pBuf->I32[2] = 0;
        pBuf->I32[3] = 0x6c010106;
        pBuf++;
        pBuf->I64[0] = (pBuf_tmp->I64[0] & 0x7df | 1) << 47 | 0x3000400000008000;
        pBuf->I64[1] = 1042;
        pBuf = &end[i][0];
        pBuf->I64[0] = 0x10000002;
        pBuf->I32[2] = 0x11000000;
        pBuf->I32[3] = 0x50000002;
        pBuf++;
        pBuf->I64[0] = 0x1000000000008001;
        pBuf->I64[1] = 14;
        pBuf++;
        pBuf->I64[0] = 0x310000b0;
        pBuf->I64[1] = 78;
        pBuf++;
        pBuf->I64[0] = 0x70000000;
        pBuf->I32[2] = 0;
        pBuf->I32[3] = 0;
    }
}

#endif
