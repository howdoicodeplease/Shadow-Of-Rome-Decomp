extern "C" void retail_om53_wait__FP7classOM(void*);

class classOM;
void om53_move(classOM* pOm)
{
    switch (*(unsigned char *)(((char*)pOm + 0x16))) {
    case 0:
        retail_om53_wait__FP7classOM((void*)(pOm));
        break;
    }
    return;
}
