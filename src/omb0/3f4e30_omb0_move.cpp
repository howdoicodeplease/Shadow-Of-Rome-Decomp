extern "C" void retail_omb0_fall__FP7classOM(void*);
extern "C" void retail_omb0_rise__FP7classOM(void*);

class classOM;
void omb0_move(classOM* pOm)
{
    switch (*(unsigned char *)(((char*)pOm + 0x16))) {
    case 0:
        retail_omb0_fall__FP7classOM((void*)(pOm));
        break;
    case 1:
        retail_omb0_rise__FP7classOM((void*)(pOm));
        break;
    case 2:
        break;
    }
    return;
}
