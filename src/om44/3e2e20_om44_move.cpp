extern "C" void retail_om44_wait__FP7classOM(void*);
extern "C" void retail_om44_fall__FP7classOM(void*);
extern "C" void retail_om44_explode__FP7classOM(void*);

class classOM;
void om44_move(classOM* pOm)
{
    switch (*(unsigned char *)(((char*)pOm + 0x16))) {
    case 0:
        retail_om44_wait__FP7classOM((void*)(pOm));
        break;
    case 1:
        retail_om44_fall__FP7classOM((void*)(pOm));
        break;
    case 2:
        retail_om44_explode__FP7classOM((void*)(pOm));
        break;
    }
    return;
}
