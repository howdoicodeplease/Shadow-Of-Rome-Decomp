extern "C" int FUN_00351920(void *);
extern "C" int FUN_00351550(void *);

extern "C" void area0b7_prog(void *pArea, int rno)
{
    if (rno == 0) {
        FUN_00351920(pArea);
    } else {
        FUN_00351550(pArea);
    }
}
