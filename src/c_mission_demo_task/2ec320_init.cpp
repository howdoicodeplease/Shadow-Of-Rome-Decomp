// Recovered from c_mission_demo_task.cpp:
// classMISSION_DEMO_IMAGE::init at 0x2ec320, 196 bytes.
// The table fields are unsigned (lbu/lhu) and the +0x14 copy is a float;
// the final -O3 after -opt full is what keeps the 196-byte schedule.

#ifndef RECOVERED_MISSION_DEMO_IMAGE_INIT_CPP
#define RECOVERED_MISSION_DEMO_IMAGE_INIT_CPP

extern signed char g_addr_4ecd50[];
extern "C" void* retail_get_tex_handle__9classVRAMFUcUi(void*, int, int);
typedef struct IMG_DATA_TBL IMG_DATA_TBL;

class classMISSION_DEMO_IMAGE {
public:
    void init(IMG_DATA_TBL* pTbl);
};

void classMISSION_DEMO_IMAGE::init(IMG_DATA_TBL* pTbl)
{
    int* self = (int*)this;
    
    *(void **)(((char*)self + 0x24)) = pTbl;
    if (*(unsigned char *)(((char*)pTbl + 1)) != 0xff) {
        void *pvVar1;
        int iVar2;
        
        iVar2 = (int)*(unsigned char *)(((char*)pTbl + 1)) * 0x100 + 0x10;
        pvVar1 = retail_get_tex_handle__9classVRAMFUcUi((void*)((void*)(void*)g_addr_4ecd50), 3, iVar2);
        *(void **)(((char*)self + 0x20)) = pvVar1;
    }
    *(signed char *)(((char*)self + 1)) = 0;
    *(signed char *)(((char*)self + 2)) = 0;
    *(signed char *)(((char*)self + 3)) = **(unsigned char **)(((char*)self + 0x24));
    *(short *)(((char*)self + 4)) = *(unsigned short *)(*(int *)(((char*)self + 0x24)) + 0x10);
    *(short *)(((char*)self + 6)) = *(unsigned short *)(*(int *)(((char*)self + 0x24)) + 0x12);
    *(short *)(((char*)self + 0x18)) = 0;
    *(int *)(((char*)self + 8)) = (int)*(short *)(*(int *)(((char*)self + 0x24)) + 4);
    *(int *)(((char*)self + 0xc)) = (int)*(short *)(*(int *)(((char*)self + 0x24)) + 6);
    *(short *)(((char*)self + 0x10)) = 0;
    *(short *)(((char*)self + 0x12)) = 0;
    *(short *)(((char*)self + 0x14)) = *(unsigned short *)(*(int *)(((char*)self + 0x24)) + 0xc);
    *(short *)(((char*)self + 0x16)) = *(unsigned short *)(*(int *)(((char*)self + 0x24)) + 0xe);
    *(float *)(((char*)self + 0x1c)) = *(float *)(*(int *)(((char*)self + 0x24)) + 0x14);
    return;
}

#endif
