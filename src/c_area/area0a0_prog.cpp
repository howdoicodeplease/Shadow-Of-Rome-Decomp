extern "C" int retail_area0a0_main__FP9classAREAi(int);
extern "C" void retail_area0a0_init__FP9classAREAi(void *);

class classAREA;

extern "C" void area0a0_prog(classAREA *pArea, int rno)
{
    if (rno == 0) {
        retail_area0a0_init__FP9classAREAi((void *)pArea);
    } else {
        retail_area0a0_main__FP9classAREAi((int)pArea);
    }
    return;
}
