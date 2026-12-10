extern "C" void retail_om49_edge_explode__FP7classOM(void*);
extern "C" void retail_om49_edge_wait__FP7classOM(void*);

class classOM;
void om49_move(classOM* pOm)
{
    unsigned char state = *(unsigned char *)(((char*)pOm + 0x16));
    if (state != 2) {
        switch (state) {
        case 0:
            retail_om49_edge_wait__FP7classOM((void*)(pOm));
            break;
        }
        goto Lend;
    }
    retail_om49_edge_explode__FP7classOM((void*)(pOm));
Lend:
    return;
}
