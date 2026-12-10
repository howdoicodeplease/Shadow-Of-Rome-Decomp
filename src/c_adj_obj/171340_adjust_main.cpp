// Recovered from c_adj_obj.cpp: adjust_main at 0x171340, 532 bytes.
// small clean C

// adjust_main at 0x171340, 532 bytes. Recovered from c_adjust.cpp.
// Pushes two collision bodies apart, picking cylinder/cylinder or
// cylinder/cube by their shape bits (0x2 cube, 0x10 fixed), and marks the
// other body hit when a pushing (0x20) main body touched it. Two pushing
// bodies are left alone.

#ifndef RECOVERED_ADJUST_MAIN_CPP
#define RECOVERED_ADJUST_MAIN_CPP

class classADJ_OBJ {
public:
    unsigned char _pad_0[0xc];
    unsigned int mAttr;             // +0xc
    unsigned char _pad_10[0x18 - 0x10];
    unsigned char mHit;             // +0x18
};

int cylinder_2_cylinder_adjust_sub(classADJ_OBJ *, classADJ_OBJ *);
int cylinder_2_cube_adjust_sub(classADJ_OBJ *, classADJ_OBJ *, int);

int adjust_main(classADJ_OBJ *pMain, classADJ_OBJ *pOther, unsigned int)
{
    unsigned int other_attr;
    int hit;

    other_attr = pOther->mAttr & 0x12;
    if (pMain->mAttr & 0x20) {
        if (pOther->mAttr & 0x20)
            return 0;
        other_attr |= 0x10;
    } else if (pMain->mAttr & 0x80) {
        other_attr |= 0x10;
    }
    if (!(pMain->mAttr & 2)) {
        switch (other_attr) {
        case 0:
            return cylinder_2_cylinder_adjust_sub(pOther, pMain);
        case 0x10:
            hit = cylinder_2_cylinder_adjust_sub(pMain, pOther);
            if (hit && (pMain->mAttr & 0x20))
                pOther->mHit = 1;
            return hit;
        case 2:
            return cylinder_2_cube_adjust_sub(pMain, pOther, 1);
        case 0x12:
            hit = cylinder_2_cube_adjust_sub(pMain, pOther, 2);
            if (hit && (pMain->mAttr & 0x20))
                pOther->mHit = 1;
            return hit;
        }
    } else {
        switch (other_attr) {
        case 0:
            return cylinder_2_cube_adjust_sub(pOther, pMain, 2);
        case 0x10:
            hit = cylinder_2_cube_adjust_sub(pOther, pMain, 1);
            if (hit && (pMain->mAttr & 0x20))
                pOther->mHit = 1;
            return hit;
        case 2:
            return cylinder_2_cube_adjust_sub(pOther, pMain, 2);
        case 0x12:
            hit = cylinder_2_cube_adjust_sub(pOther, pMain, 1);
            if (hit && (pMain->mAttr & 0x20))
                pOther->mHit = 1;
            return hit;
        }
    }
    return 0;
}

#endif
