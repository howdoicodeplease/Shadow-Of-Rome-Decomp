extern unsigned int DAT_004bfb40;
extern int DAT_004bfb30[];

class classBGM_TASK {
public:
    unsigned char pad[8];
    int* mpWork[1];
    void Set_onmemory_stream(unsigned char str_id, unsigned short resource_id);
};

void classBGM_TASK::Set_onmemory_stream(unsigned char str_id, unsigned short resource_id)
{
    unsigned int rid = resource_id;
    int v;
    if (DAT_004bfb40 <= rid) {
        v = 0;
    } else {
        v = DAT_004bfb30[rid];
    }
    *(int *)((char *)mpWork[str_id] + 0x18) = v;
}
