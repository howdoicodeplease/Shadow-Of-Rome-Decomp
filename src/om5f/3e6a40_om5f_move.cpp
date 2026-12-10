extern "C" void retail_om5f_wait__FP7classOM(void*);
extern "C" void retail_om5f_down__FP7classOM(void*);
extern "C" void retail_om5f_wait2__FP7classOM(void*);

class classOM;
void om5f_move(classOM* pOm)
{
    switch (*(unsigned char *)(((char*)pOm + 0x16))) {
    case 0:
        retail_om5f_wait__FP7classOM((void*)(pOm));
        break;
    case 1:
        retail_om5f_down__FP7classOM((void*)(pOm));
        break;
    case 2:
        retail_om5f_wait2__FP7classOM((void*)(pOm));
        break;
    case 3:
        break;
    }
    return;
}
