extern "C" void retail_oma4_wait__FP7classOM(void*);
extern "C" void retail_oma4_fall__FP7classOM(void*);
extern "C" void retail_oma4_ev_fall__FP7classOM(void*);

class classOM;
void oma4_move(classOM* pOm)
{
    switch (*(unsigned char *)(((char*)pOm + 0x16))) {
    case 0:
        retail_oma4_wait__FP7classOM((void*)(pOm));
        break;
    case 1:
        retail_oma4_fall__FP7classOM((void*)(pOm));
        break;
    case 2:
        retail_oma4_ev_fall__FP7classOM((void*)(pOm));
        break;
    }
    return;
}
