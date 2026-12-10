extern "C" void FUN_0012c5c0(void *, void *);
extern unsigned char DAT_004bd6c0[];

class classHIT {
public:
    void free();
};
class classOM;

void Om5d_quit_prog(classOM* om)
{
    ((classHIT *)((char *)om + 0x430))->free();
    void* p = *(void **)((char *)om + 0x780);
    if (p != 0) {
        FUN_0012c5c0((void *)DAT_004bd6c0, p);
    }
}
