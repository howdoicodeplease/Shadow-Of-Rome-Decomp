// Salvo_check_ok_com3  0x3b0f30  (116 bytes)  from salvo_check_opt.cpp
// Salvo_check_ok_com3.  Sets bit (work byte +1 & 31) in the 32-bit word at
// pSalvo + 0xa30 + ((work byte +1) >> 5) * 4, then returns 3 when the byte at
// pSalvo + 0x730 + work[+1] is non-zero.  Otherwise it opens salvo work 7 and
// returns 1.
//
// The index must be an `int` local (zero-extended lbu but arithmetic `sra`),
// and both accesses have to be struct member arrays (m730 at +0x730, m_a30 at
// +0xa30): that makes MWCC form `addu index,base` and fold the member offsets,
// matching retail's two commutative-add encodings.  The zero test wraps the
// open in `if (== 0)` so the return-3 block lands out of line.

class classSALVO_CHECK {
public:
    char pad730[0x730];
    unsigned char m730[0x300];
    unsigned int m_a30[8];
};

class SALVO_CHECK_WORK {
public:
    char pad1[1];
    unsigned char m1;
};

extern unsigned char DAT_0055fd00[];

extern "C" void *retail_salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER(
    void *, int, void *);

int Salvo_check_ok_com3(classSALVO_CHECK *pSalvo, SALVO_CHECK_WORK *pWork)
{
    int n = pWork->m1;
    pSalvo->m_a30[n >> 5] |= 1 << (n & 0x1f);
    if (pSalvo->m730[pWork->m1] == 0) {
        retail_salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER(
            DAT_0055fd00, 7, 0);
        return 1;
    }
    return 3;
}
