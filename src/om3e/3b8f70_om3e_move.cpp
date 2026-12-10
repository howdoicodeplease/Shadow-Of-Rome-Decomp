extern "C" void retail_om3e_box_explode__FP7classOM(void*);

class classOM;
void om3e_move(classOM* pOm)
{
    switch (*(unsigned char *)(((char*)pOm + 0x16))) {
    case 0:
        retail_om3e_box_explode__FP7classOM((void*)(pOm));
        break;
    }
    *(short *)(((char*)pOm + 0x270)) = *(short *)(((char*)pOm + 0x270)) + 1;
    return;
}

static void om3e_move_pad()
{
}
