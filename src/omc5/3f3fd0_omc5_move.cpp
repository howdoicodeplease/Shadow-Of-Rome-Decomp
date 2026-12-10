extern "C" void retail_omc5_wait__FP7classOM(void*);
extern "C" void retail_omc5_pull__FP7classOM(void*);

class classOM;
void omc5_move(classOM* pOm)
{
    switch (*(unsigned char *)(((char*)pOm + 0x16))) {
    case 0:
        retail_omc5_wait__FP7classOM((void*)(pOm));
        break;
    case 1:
        retail_omc5_pull__FP7classOM((void*)(pOm));
        break;
    case 2:
        break;
    }
    *(unsigned char *)(((char*)pOm + 0x5a0)) = 0;
    *(unsigned char *)(((char*)pOm + 0x5a1)) = 0;
    *(unsigned short *)(((char*)pOm + 0x5a2)) = 0;
    *(unsigned int *)(((char*)pOm + 0x5a4)) = 0;
    return;
}
