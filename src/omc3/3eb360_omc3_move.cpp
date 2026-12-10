extern "C" void retail_omc3_wait__FP7classOM(void*);
extern "C" void retail_omc3_explode__FP7classOM(void*);

class classOM;
void omc3_move(classOM* pOm)
{
    switch (*(unsigned char *)(((char*)pOm + 0x16))) {
    case 0:
        retail_omc3_wait__FP7classOM((void*)(pOm));
        break;
    case 2:
        retail_omc3_explode__FP7classOM((void*)(pOm));
        break;
    }
    *(short *)(((char*)pOm + 0x270)) = *(short *)(((char*)pOm + 0x270)) + 1;
    return;
}
