// Recovered from c_efc1b.cpp: classEFC1B::efc1b02_init at 0x31fa70,
// 288 bytes.
// The address expressions add a byte offset to a char pointer; casting the
// base to unsigned int* would scale it twice. The 0xfff9 store is a signed
// short -7, and `doubled` keeps the sll ahead of the srl.

extern unsigned char g_addr_46b270[];
extern unsigned char g_addr_4a1108[];
extern unsigned char g_addr_4ec270[];
extern unsigned char g_addr_568f50[];
extern "C" int retail_Calc_vector_direction__FPf(void*);
extern "C" void retail_efc_col_set__14classEFC_COLORFP11classEFFECTUiUi(void*, void*, int, int);

class classEFC1B {
public:
    void efc1b02_init(unsigned char kind);
};

void classEFC1B::efc1b02_init(unsigned char kind)
{
    unsigned int* self = (unsigned int*)this;
    unsigned int uVar1;
    unsigned int uVar2;
    
    *(unsigned short *)(((char*)self + 0x10)) = *(unsigned short *)(((char*)self + 0x10)) | 0x147;
    *(unsigned int *)(((char*)self + 0x20)) = *(unsigned int *)((unsigned char *)g_addr_46b270 + (unsigned int)kind * 4);
    *(unsigned char *)(((char*)self + 0x13)) = kind;
    uVar1 = *(unsigned int*)(unsigned int*)g_addr_4ec270;
    unsigned int doubled = uVar1 * 2;
    uVar2 = (doubled + (uVar1 >> 0x1f) + 1) ^ 0x873ca9e5;
    *(unsigned int*)(unsigned int*)g_addr_4ec270 = uVar2;
    *(unsigned int *)(((char*)self + 0x24)) = uVar2 & 0xfff0000;
    *(unsigned char *)(((char*)self + 0x2c)) = 0;
    *(unsigned char *)(((char*)self + 0x12)) = 1;
    *(unsigned char *)(((char*)self + 0x4e)) = 2;
    *(short *)(((char*)self + 0x28)) = -7;
    *(int *)(((char*)self + 0x1c)) =
         *(int *)(((char*)self + 0x18)) + *(int *)(*(int *)(((char*)self + 0x18)) + 0x24) * 4;
    *(unsigned char *)(((char*)self + 0x2a)) = *(unsigned char *)(*(int *)(((char*)self + 0x1c)) + 2);
    if (2 < *(unsigned char *)(((char*)self + 0x13))) {
        *(unsigned short *)(((char*)self + 0xa6)) = 600;
    }
    *(unsigned int *)(((char*)self + 0xb0)) = (unsigned int)*(unsigned short *)((unsigned char *)g_addr_4a1108 + (unsigned int)kind * 2);
    uVar1 = retail_Calc_vector_direction__FPf((void*)((void *)(((char*)self + 0x80))));
    *(unsigned int *)(((char*)self + 0x48)) = uVar1;
    *(unsigned short *)(((char*)self + 0x4c)) = *(unsigned short *)(((char*)self + 0x26));
    retail_efc_col_set__14classEFC_COLORFP11classEFFECTUiUi((void*)((void*)(void*)g_addr_568f50), (void*)(self), (int)(0x2000011), (int)(0));
    return;
}
