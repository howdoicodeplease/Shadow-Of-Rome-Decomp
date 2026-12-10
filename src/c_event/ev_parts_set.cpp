class classOBJ_MODEL;

class classEVENT {
public:
    unsigned char pad0[0x284];
    unsigned int mStatus;
    unsigned char pad1[0x2b0 - 0x288];
    unsigned char* mpProc;
    unsigned char pad2[0x2b8 - 0x2b4];
    classOBJ_MODEL* mpCurrent_work;
    int ev_parts_set();
};

int classEVENT::ev_parts_set()
{
    unsigned char parts_no;
    mpProc++;
    parts_no = *mpProc++;
    if ((mStatus & 0x802) != 0) goto end;
    if (mpCurrent_work == (classOBJ_MODEL *)-1) goto end;
    if (*mpProc == 0) {
        *(unsigned int *)((char *)mpCurrent_work + 1744 + (parts_no >> 5) * 4) |= 1 << (parts_no & 0x1f);
    } else {
        *(unsigned int *)((char *)mpCurrent_work + 1728 + (parts_no >> 5) * 4) |= 1 << (parts_no & 0x1f);
    }
end:
    mpProc++;
    return 1;
}
