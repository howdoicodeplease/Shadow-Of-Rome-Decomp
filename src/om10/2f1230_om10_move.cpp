extern "C" void retail_om10_tree_wait__FP7classOM(void*);
extern "C" void retail_om10_tree_explode__FP7classOM(void*);

class classOM;
void om10_move(classOM* pOm)
{
    switch (*(unsigned char *)(((char*)pOm + 0x16))) {
    case 0:
        retail_om10_tree_wait__FP7classOM((void*)(pOm));
        break;
    case 2:
        retail_om10_tree_explode__FP7classOM((void*)(pOm));
        break;
    }
    *(short *)(((char*)pOm + 0x270)) = *(short *)(((char*)pOm + 0x270)) + 1;
    return;
}
