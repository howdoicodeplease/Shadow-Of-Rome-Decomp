extern "C" void retail_die_start__15classEMNPC_COREFi(void*, int);

class classEMNPC_CORE {
public:
    void hold_damage_quit();
};

void classEMNPC_CORE::hold_damage_quit()
{
    unsigned int* self = (unsigned int*)this;
    int v;

    v = *(int *)(((char*)self + 0x484));
    *(unsigned int *)(((char*)self + 0x478)) = v;
    *(unsigned int *)(((char*)self + 0x474)) = v;
    *(unsigned char *)(((char*)self + 0x71c)) = 1;
    *(unsigned char *)(((char*)self + 0x66f)) = 0;
    *(unsigned char *)(((char*)self + 0x72c)) = 0;
    *(unsigned char *)(((char*)self + 0x7ca)) = 0;
    if (*(short *)(((char*)self + 0x382)) < 0) {
        retail_die_start__15classEMNPC_COREFi((void*)(self), (int)(0));
    }
    else {
        *(unsigned char *)(((char*)self + 0x15)) = 1;
        *(unsigned char *)(((char*)self + 0x16)) = 0;
        *(unsigned char *)(((char*)self + 0x17)) = 0;
        *(unsigned int *)(((char*)self + 0x738)) = 0;
        *(unsigned char *)(((char*)self + 0x48c)) = 0;
        *(unsigned char *)(((char*)self + 0x4c9)) = 0;
        *(unsigned char *)(((char*)self + 0x756)) = 0;
    }
    return;
}
