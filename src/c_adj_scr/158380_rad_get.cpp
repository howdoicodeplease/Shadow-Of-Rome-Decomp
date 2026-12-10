class classADJ_SCR {
public:
    float rad_get(int no);
};

float classADJ_SCR::rad_get(int no)
{
    int off = no * 0x50;
    int ptr = *(int *)(((char*)this + 0x1c));
    int addr = ptr + off;
    if (ptr == 0) {
        return 0.0f;
    }
    return *(float *)(addr + 0x10);
}
