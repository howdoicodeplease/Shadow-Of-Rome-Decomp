extern unsigned char DAT_004ea0d0;
extern "C" int FUN_001e6580(void *, long);

extern "C" int get_scene_no(void *self, short index)
{
    int value = FUN_001e6580(&DAT_004ea0d0, index);
    unsigned int offset = value * 2;
    unsigned int address = offset + (unsigned int)self;
    return *(unsigned short *)((char *)address + 3890);
}
