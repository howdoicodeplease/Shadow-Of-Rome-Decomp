extern "C" void retail_om9d_wait__FP7classOM(void*);

class classOM;
void om9d_move(classOM* pOm)
{
    switch (*(unsigned char *)(((char*)pOm + 0x16))) {
    case 0:
        retail_om9d_wait__FP7classOM((void*)(pOm));
        break;
    default:
        break;
    }
    return;
}
