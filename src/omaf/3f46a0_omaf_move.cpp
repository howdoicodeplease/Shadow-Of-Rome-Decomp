extern "C" void retail_omaf_fall__FP7classOM(void*);
extern "C" void retail_omaf_wait__FP7classOM(void*);

class classOM;
void omaf_move(classOM* pOm)
{
    unsigned char state = *(unsigned char *)(((char*)pOm + 0x16));
    if (state != 1) {
        switch (state) {
        case 0:
            retail_omaf_wait__FP7classOM((void*)(pOm));
            break;
        }
        goto Lend;
    }
    retail_omaf_fall__FP7classOM((void*)(pOm));
Lend:
    return;
}
