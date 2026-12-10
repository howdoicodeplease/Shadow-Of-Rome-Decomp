extern "C" void retail_om4d_wait__FP7classOM(void*);
extern "C" void retail_om4d_down__FP7classOM(void*);

class classOM;
void om4d_move(classOM* pOm)
{
    switch (*(unsigned char *)(((char*)pOm + 0x16))) {
    case 0:
        retail_om4d_wait__FP7classOM((void*)(pOm));
        break;
    case 1:
        retail_om4d_down__FP7classOM((void*)(pOm));
        break;
    case 2:
        break;
    }
    return;
}
