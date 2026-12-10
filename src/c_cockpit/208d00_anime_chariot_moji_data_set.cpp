// anime_chariot_moji_data_set  0x208d00  (248 B)  from cockpit.cpp
// allocated ANM +0x43a8 (4012 B from 0x4bd6c0), heap +0x4430, tex(3,1810).  Frees/reuses the LZ buffer, initialises the ANM object, copies
// the source bytes into the heap block, anm_data_set(anm, heap), then
// attaches the texture handle.  The ANM object must be a named member so
// MWCC recomputes its address instead of CSE-hoisting it into a saved
// register.  Verified byte-exact.

extern "C" void retail_free__9classHEAPFPv(void*, void*);
extern "C" void* retail_malloc__9classHEAPFUii(void*, unsigned int, int);
extern "C" int ext_00125ba0(int, int, int);
extern "C" void retail_anm_init__12classANM_SPRFv(void*);
extern "C" int retail_anm_data_set__12classANM_SPRFPv(void*, void*);
extern "C" void retail_tex_data_set__12classANM_SPRFP15classTEX_HANDLE(void*, void*);
extern "C" void* retail_get_tex_handle__9classVRAMFUcUi(void*, int, int);
extern unsigned char DAT_004bd6c0;
extern unsigned char DAT_004ec4bc;
extern unsigned char DAT_004ecd50;

class classCOCKPIT {
public:
    char pad0[17320];
    void *mpAnm;
    char pad1[132];
    void *mpHeap;
    void anime_chariot_moji_data_set(unsigned char *, unsigned int);
};

void classCOCKPIT::anime_chariot_moji_data_set(unsigned char *src, unsigned int size)
{
    mpAnm = retail_malloc__9classHEAPFUii((void *)&DAT_004bd6c0, 4012, 16);
    if (mpAnm == 0)
        return;
    if (mpHeap != 0) {
        retail_free__9classHEAPFPv((void *)&DAT_004ec4bc, mpHeap);
        mpHeap = 0;
    }
    if (mpHeap == 0) {
        mpHeap = retail_malloc__9classHEAPFUii((void *)&DAT_004ec4bc, size, 16);
        if (mpHeap == 0)
            return;
    }
    retail_anm_init__12classANM_SPRFv(mpAnm);
    ext_00125ba0((int)mpHeap, (int)src, (int)size);
    if (retail_anm_data_set__12classANM_SPRFPv(mpAnm, mpHeap) != 1)
        return;
    retail_tex_data_set__12classANM_SPRFP15classTEX_HANDLE(
        mpAnm, retail_get_tex_handle__9classVRAMFUcUi((void *)&DAT_004ecd50, 3, 1810));
}
