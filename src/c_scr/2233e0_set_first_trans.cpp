// set_first_trans  0x2233e0  (228 B)  from c_scr.cpp
// classMODEL_SCR::set_first_trans.  Builds the GIF/VIF and DMA tag blocks for
// the first-transition screen effect at pFenv, points the per-work-buffer slot
// arrays at them, and returns the address just past the MD_SCR_FIRST_TRANS.
//
// The two 28-bit address fields are explicit masks, as in the other tag
// builders:
//
//   tag = (((unsigned long)p & 0x0fffffff) << 32) | <qwc/mark/id word>;
//
// The decisive details are the statement order and the indexed-array form
// `((T **)((char *)this + K))[wb_id] = ...`.  Computing `this + wb_id * 4`
// once into a local and using raw stores changes the interference graph and
// scrambles the allocation (48 of 57 words); writing each slot as its own
// index expression preserves retail's exact register assignment.  Likewise
// `pOt_link` must be introduced after the 0x190/0x188 stores: hoisting it to
// the declarations schedules its `addiu` elsewhere.  Verified byte-exact.

class QWORD {
public:
    unsigned long I64[2];
};

class MD_SCR_FIRST_ENV {
public:
    QWORD Gif_tag;
    QWORD Fogcol;
    QWORD Clamp;
};

class MD_SCR_FIRST_TRANS;

class classMODEL_SCR {
public:
    unsigned char *set_first_trans(MD_SCR_FIRST_ENV *pFenv, unsigned int wb_id);
};

unsigned char *classMODEL_SCR::set_first_trans(MD_SCR_FIRST_ENV *pFenv,
                                               unsigned int wb_id)
{
    MD_SCR_FIRST_TRANS *pFt = (MD_SCR_FIRST_TRANS *)(pFenv + 1);

    ((MD_SCR_FIRST_TRANS **)((char *)this + 0x168))[wb_id] = pFt;
    ((MD_SCR_FIRST_ENV **)((char *)this + 0x180))[wb_id] = pFenv;

    unsigned long *e = (unsigned long *)pFenv;
    e[0] = 0x1000000000008002UL;
    e[1] = 0xe;
    e[2] = 0x404040;
    e[3] = 0x3d;
    e[4] = 0;
    e[5] = 8;

    ((MD_SCR_FIRST_TRANS **)((char *)this + 0x178))[wb_id] = pFt;
    ((float **)((char *)this + 0x190))[wb_id] = (float *)((char *)pFt + 0x60);
    ((float **)((char *)this + 0x188))[wb_id] = (float *)((char *)pFt + 0x20);

    unsigned long *q = (unsigned long *)pFt;
    char *pOt_link = (char *)pFt + 0xa0;
    q[0] = (((unsigned long)pFenv) & 0xfffffff) << 32 | 0x30000003;
    *(unsigned int *)((char *)q + 8) = 0;
    *(unsigned int *)((char *)q + 12) = 0x50000003;
    q[2] = (((unsigned long)pOt_link) & 0xfffffff) << 32 | 0x20000008;
    *(unsigned int *)((char *)q + 24) = 0x01000404;
    *(unsigned int *)((char *)q + 28) = 0x6c0803f8;
    ((void **)((char *)this + 0x170))[wb_id] = pOt_link;
    q[20] = 0x70000000;
    *(unsigned int *)((char *)q + 168) = 0;
    *(unsigned int *)((char *)q + 172) = 0;
    return (unsigned char *)((char *)pFt + 0xb0);
}
