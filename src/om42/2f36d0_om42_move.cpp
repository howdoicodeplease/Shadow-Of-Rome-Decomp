extern "C" void retail_om42_item_wait__FP7classOM(void*);

class classOM;
void om42_move(classOM* pOm)
{
    switch (*(unsigned char *)(((char*)pOm + 0x16))) {
    case 0:
        retail_om42_item_wait__FP7classOM((void*)(pOm));
        break;
    }
    *(short *)(((char*)pOm + 0x270)) = *(short *)(((char*)pOm + 0x270)) + 1;
    return;
}
