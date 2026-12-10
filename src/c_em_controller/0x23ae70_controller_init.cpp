extern "C" void ext_00125d58(void*, int, int);
extern "C" void ext_00231940(void*, void*, void*, void*, void*);
extern "C" void FUN_002376d0();
extern "C" void FUN_00235860();
extern "C" void FUN_002353f0();

class classEM_CONTROLLER {
public:
    void controller_init();
};

void classEM_CONTROLLER::controller_init()
{
    unsigned int* self = (unsigned int*)this;

    ext_00125d58((void*)(self), 0, 0xbd0);
    ext_00231940((void*)(self), (void*)(self), (void*)(FUN_002376d0), (void*)(FUN_00235860), (void*)(FUN_002353f0));
    *(unsigned short *)(((char*)self + 0x664)) = 0x10;
    *(unsigned short *)(((char*)self + 0x666)) = 0x38;
    *(unsigned short *)(((char*)self + 0xba6)) = 0x38;
    *(unsigned short *)(((char*)self + 0x654)) = 0x400;
    *(signed char *)(((char*)self + 0x69a)) = -1;
    *(signed char *)(((char*)self + 0x684)) = -1;
    *(signed char *)(((char*)self + 0x685)) = -1;
    *(unsigned int *)(((char*)self + 0x668)) = 0x41f00000;
    *(unsigned int *)(((char*)self + 0x66c)) = 0x447a0000;
    *(unsigned short *)(((char*)self + 0x670)) = 0x180;
    *(unsigned char *)(((char*)self + 0xbaf)) = 2;
    return;
}
