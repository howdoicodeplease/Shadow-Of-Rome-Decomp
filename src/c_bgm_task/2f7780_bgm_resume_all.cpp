class classBGM_TASK {
public:
    void bgm_resume_all(unsigned char no, float vol);
};

void classBGM_TASK::bgm_resume_all(unsigned char no, float vol)
{
    for (int i = 0; i < 4; i++) {
        unsigned int idx = i & 0xff;
        unsigned char* slot = (unsigned char*)this + idx;
        if (*(unsigned char *)(slot + 0x38) & 4) {
            *(unsigned char *)(slot + 0x30) = 5;
            *(unsigned char *)(slot + 0x34) = 0;
            *(float *)((char*)this + idx * 4 + 0x4c) = vol;
        }
    }
}
