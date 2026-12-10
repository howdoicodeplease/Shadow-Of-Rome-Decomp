extern unsigned short DAT_004be2ea;
extern unsigned char DAT_004be2f5;
extern unsigned char Savedata[];
extern "C" void set_scene_no__13classSAVEDATAFUsUs(void*, unsigned short, short);

class classEVENT {
public:
    unsigned char pad0[0x284];
    unsigned int mStatus;
    unsigned char pad1[0x2b0 - 0x288];
    unsigned char* mpProc;
    int ev_area_jmp();
};

int classEVENT::ev_area_jmp()
{
    int scene_no;
    mpProc++;
    DAT_004be2ea = mpProc[0] | (mpProc[1] << 8);
    mpProc += 2;
    DAT_004be2f5 = *mpProc++;
    scene_no = *(signed char *)mpProc++;
    if (scene_no >= 0) {
        set_scene_no__13classSAVEDATAFUsUs(Savedata, DAT_004be2ea, (signed char)scene_no);
    }
    mStatus |= 0x20;
    return 2;
}
