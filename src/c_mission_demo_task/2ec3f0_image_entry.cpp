// Recovered from c_mission_demo_task.cpp:
// classMISSION_DEMO_TASK::image_entry at 0x2ec3f0, 184 bytes.

#ifndef RECOVERED_IMAGE_ENTRY_CPP
#define RECOVERED_IMAGE_ENTRY_CPP

class classMISSION_DEMO_IMAGE {
public:
    char pad0[0x2c];
    classMISSION_DEMO_IMAGE *m2c;
    void entry(unsigned char);
};
class classPRIM_OT {
public:
    void entry(void *, unsigned int);
};
class classGS_BLOCK {
public:
    unsigned int m0;
    unsigned int m4;
    unsigned int m8;
    unsigned int mC;
    unsigned int m10;
    unsigned int m14;
    unsigned int m18;
};
class classMISSION_DEMO_TASK {
public:
    char pad0[8];
    unsigned char m8;
    char pad1[0x10 - 9];
    classMISSION_DEMO_IMAGE *m10;
    void image_entry();
};

extern "C" classMISSION_DEMO_IMAGE *DAT_004ecd3c;
extern "C" classPRIM_OT DAT_004f07f0;

void classMISSION_DEMO_TASK::image_entry()
{
    classMISSION_DEMO_IMAGE *node = m10;
    while (node != 0) {
        node->entry(m8);
        node = node->m2c;
    }
    classGS_BLOCK *p = (classGS_BLOCK *)DAT_004ecd3c;
    p->m0 = 0x80000000;
    p->m4 = 0x18180006;
    p->m8 = 0x80000000;
    p->m10 = 0x79007000;
    p->m14 = 0x00fffff8;
    p->m18 = 0x1c002000;
    DAT_004f07f0.entry(p, 0);
    DAT_004ecd3c = (classMISSION_DEMO_IMAGE *)((char *)p + 32);
}

#endif
