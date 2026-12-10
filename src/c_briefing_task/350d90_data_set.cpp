// data_set  0x350d90  (192 B)  from briefing_memo.cpp
// Frees any previous heap block (+0x14), allocates a 16-aligned replacement
// from the 0x4ec4bc heap, copies the source into it, binds the embedded ANM
// object at +0x18 via anm_data_set, and attaches texture handle 1 (line 18).
// Naming the embedded object mAnm is required: raw (char*)this+0x18 in both
// calls is CSE-hoisted into a callee-saved register, which adds an instruction
// and swaps the size/result registers.  Verified byte-exact.

extern "C" void retail_free__9classHEAPFPv(void*, void*);
extern "C" void* retail_malloc__9classHEAPFUii(void*, unsigned int, int);
extern "C" int ext_00125ba0(int, int, int);
extern "C" int retail_anm_data_set__12classANM_SPRFPv(void*, void*);
extern "C" void retail_tex_data_set__12classANM_SPRFP15classTEX_HANDLE(void*, void*);
extern "C" void* retail_get_tex_handle__9classVRAMFUcUi(void*, int, int);
extern unsigned char DAT_004ec4bc;
extern unsigned char DAT_004ecd50;

class classBRIEFING_MEMO {
public:
    char pad0[0x14];
    void *mpHeap;
    char mAnm[0x100];
    int data_set(void *, unsigned int);
};

int classBRIEFING_MEMO::data_set(void *src, unsigned int size)
{
    int ret = 0;
    if (mpHeap != 0) {
        retail_free__9classHEAPFPv((void *)&DAT_004ec4bc, mpHeap);
        mpHeap = 0;
    }
    mpHeap = retail_malloc__9classHEAPFUii((void *)&DAT_004ec4bc, size, 16);
    if (mpHeap == 0)
        goto end;
    ext_00125ba0((int)mpHeap, (int)src, (int)size);
    ret = retail_anm_data_set__12classANM_SPRFPv(mAnm, mpHeap);
    if (ret != 1)
        goto end;
    retail_tex_data_set__12classANM_SPRFP15classTEX_HANDLE(
        mAnm, retail_get_tex_handle__9classVRAMFUcUi((void *)&DAT_004ecd50, 1, 18));
end:
    return ret;
}
