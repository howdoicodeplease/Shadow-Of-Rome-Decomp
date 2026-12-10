extern "C" void* FUN_001d7b90(void*, unsigned char, unsigned char, unsigned char);
extern unsigned char DAT_004e8080[];

class classAREA;

void area004_prog(classAREA *pArea, int rno)
{
    if (rno == 0) {
        if (*(short *)0x4be2e0 != 0) {
            struct ACT { unsigned char pad[0xe]; short flags; };
            ACT* v = (ACT *)FUN_001d7b90((void *)DAT_004e8080, 3, 1, 0);
            if (v != 0) {
                v->flags = v->flags & 0xfff;
                v->flags = v->flags | 0x1000;
            }
        }
    }
}
