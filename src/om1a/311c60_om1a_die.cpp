// om1a_die  0x311c60  (192 bytes)  from om1a.cpp
// Releases the om1a script object: deletes the ACT_ATR_PARAM at tail.f12
// through the classACT_ATR at 0x4e8080, then, while tail.flag8 is set, removes
// the four ADJ_SCR_PRIM_HANDLEs at p76c + 0/0xc/0x18/0x24 through the
// classADJ_SCR_MAN at 0x4c8a60 and clears tail.flag8.  The state quad is then
// set to (2, 1, 0, 0).
//
// Two separately named tail pointers are required: `t1` for the f12 block and
// `t2` for the flag8 block.  With one shared local MWCC reuses s1 for both and
// only four words differ (the s0/s1 split and one nop); with direct
// `pOm->tail` accesses it folds the tail address into the displacements and
// the whole schedule changes.

extern "C" void retail_hit_delete__12classACT_ATRFP13classACT_ATR_PARAM(void*, void*);
extern "C" void retail_remove_add_model__16classADJ_SCR_MANFP19classADJ_SCR_PRIM_HANDLE(void*, void*);
extern unsigned char DAT_004c8a60;
extern unsigned char DAT_004e8080;

struct OM_TAIL {
    void* f0;
    void* f4;
    union { unsigned char flag8; unsigned int word8; };
    void* f12;
};

class classOM {
public:
    unsigned char pad0[0x14];
    unsigned char mRno0;
    unsigned char mRno1;
    unsigned char mRno2;
    unsigned char mRno3;
    unsigned char pad1[0x76c - 0x18];
    void* p76c;
    unsigned char pad2[0x10];
    OM_TAIL tail;
};

void om1a_die(classOM* pOm)
{
    OM_TAIL* t1 = &pOm->tail;
    if (t1->f12 != 0) {
        retail_hit_delete__12classACT_ATRFP13classACT_ATR_PARAM(
            (void*)(&DAT_004e8080), t1->f12);
        t1->f12 = 0;
    }
    OM_TAIL* t2 = &pOm->tail;
    if (t2->flag8 != 0) {
        void *pOf = pOm->p76c;
        if (pOf != 0) {
            retail_remove_add_model__16classADJ_SCR_MANFP19classADJ_SCR_PRIM_HANDLE(
                (void*)(&DAT_004c8a60), pOf);
            retail_remove_add_model__16classADJ_SCR_MANFP19classADJ_SCR_PRIM_HANDLE(
                (void*)(&DAT_004c8a60), (void*)((char*)pOf + 0xc));
            retail_remove_add_model__16classADJ_SCR_MANFP19classADJ_SCR_PRIM_HANDLE(
                (void*)(&DAT_004c8a60), (void*)((char*)pOf + 0x18));
            retail_remove_add_model__16classADJ_SCR_MANFP19classADJ_SCR_PRIM_HANDLE(
                (void*)(&DAT_004c8a60), (void*)((char*)pOf + 0x24));
            t2->flag8 = 0;
        }
    }
    pOm->mRno0 = 2;
    pOm->mRno1 = 1;
    pOm->mRno2 = 0;
    pOm->mRno3 = 0;
}
