extern "C" void retail_parts_color_change__10classMODELFUii(void*, int, int);
extern "C" void retail_parts_disp_change__10classMODELFii(void*, int, int);

class classEMNPC_CORE {
public:
    void chop_parts_disp_off(int parts);
};

void classEMNPC_CORE::chop_parts_disp_off(int parts)
{
    unsigned int* self = (unsigned int*)this;
    if (*(unsigned char*)0x551410 != 0) {
        retail_parts_color_change__10classMODELFUii((void*)((void *)(((char*)self + 0x50))), (int)(0x7f3f3f), (int)(parts));
    } else {
        retail_parts_disp_change__10classMODELFii((void*)((void *)(((char*)self + 0x50))), (int)(1), (int)(parts));
    }
    return;
}
