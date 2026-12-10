// data_set_heap  0x32be70  (184 B)  from palselect_task.cpp
// PALSELECT_TASK form of the heap data setter: allocate 16-aligned into
// +0xc, reject null block/object at +0x8, copy the source into the block,
// anm_data_set(object, block), then attach texture handle 3 (line 3344)
// to the object.  Verified byte-exact.

extern "C" void* retail_malloc__9classHEAPFUii(void*, unsigned int, int);
extern "C" int ext_00125ba0(int, int, int);
extern "C" int retail_anm_data_set__12classANM_SPRFPv(void*, void*);
extern "C" void retail_tex_data_set__12classANM_SPRFP15classTEX_HANDLE(void*, void*);
extern "C" void* retail_get_tex_handle__9classVRAMFUcUi(void*, int, int);
extern unsigned char DAT_004bd6c0;
extern unsigned char DAT_004ecd50;

class classPALSELECT_TASK {
public:
    char pad0[0x8];
    void *mpData;
    void *mpHeap;
    int data_set_heap(void *, unsigned int);
};

int classPALSELECT_TASK::data_set_heap(void *src, unsigned int size)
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
        mpData, retail_get_tex_handle__9classVRAMFUcUi((void *)&DAT_004ecd50, 3, 3344));
end:
    return ret;
}
