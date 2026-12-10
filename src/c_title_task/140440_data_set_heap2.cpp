// data_set_heap2  0x140440  (184 B)  from title_task.cpp
// Allocates a 16-aligned block into +0x18, rejects a null block/object, copies
// the source bytes into the block, binds it through anm_data_set, and on
// success attaches texture handle 3 (+0x1910 line 6416) to the ANM object at +0xc.
// The copy destination is the allocated block (+0x18), which keeps its pointer
// in a0 across the object test.  Verified byte-exact.

extern "C" void* retail_malloc__9classHEAPFUii(void*, unsigned int, int);
extern "C" int ext_00125ba0(int, int, int);
extern "C" int retail_anm_data_set__12classANM_SPRFPv(void*, void*);
extern "C" void retail_tex_data_set__12classANM_SPRFP15classTEX_HANDLE(void*, void*);
extern "C" void* retail_get_tex_handle__9classVRAMFUcUi(void*, int, int);
extern unsigned char DAT_004bd6c0;
extern unsigned char DAT_004ecd50;

class classTITLE_TASK {
public:
    char pad0[12];
    void *mpData;
    char pad1[8];
    void *mpHeap;
    int data_set_heap2(void *, unsigned int);
};

int classTITLE_TASK::data_set_heap2(void *src, unsigned int size)
{
    int ret = 0;
    mpHeap = retail_malloc__9classHEAPFUii((void *)&DAT_004bd6c0, size, 16);
    if (mpHeap == 0)
        goto end;
    if (mpData == 0)
        goto end;
    ext_00125ba0((int)mpHeap, (int)src, (int)size);
    ret = retail_anm_data_set__12classANM_SPRFPv(mpData, mpHeap);
    if (ret != 1)
        goto end;
    retail_tex_data_set__12classANM_SPRFP15classTEX_HANDLE(
        mpData, retail_get_tex_handle__9classVRAMFUcUi((void *)&DAT_004ecd50, 3, 6416));
end:
    return ret;
}
