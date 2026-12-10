class classBGM_TASK {
public:
    void bgm_resume(unsigned char no, unsigned char track, float vol);
};

void classBGM_TASK::bgm_resume(unsigned char no, unsigned char track, float vol)
{
    unsigned int base = (unsigned int)this;
    unsigned char* slot = (unsigned char*)((unsigned int)no + base);
    if ((*(unsigned char *)(slot + 0x38) & 4) == 0) {
        return;
    }
    *(unsigned char *)(slot + 0x30) = 5;
    *(unsigned char *)(slot + 0x34) = 0;
    unsigned int idx = no * 4;
    unsigned int addr = idx + base;
    *(float *)(addr + 0x4c) = vol;
}
