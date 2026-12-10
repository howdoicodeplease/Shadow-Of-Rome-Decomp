// PHYSICS_get_total_vertex_num  0x32c0e0  (120 B)  from c_physics.cpp
// Scans the model's parts for a group whose joint number matches.  The ushort
// at model+0x68 is the part count; the part table is at +0x78 (stride 0x50)
// and the group table at +0x7c (stride 0x180).  A part is considered when bit
// 0x80 of its +0x28 byte is set.  For that part, group+0x14 points to an
// object, that object's +0x10 points to a byte, and `byte >> 2` must equal the
// joint number.  The match returns the ushort at the object base; otherwise 0.
//
// The group pointer must be initialized INSIDE the loop as
// `pModel->mGroups + parts_no * 0x180`.  MWCC then hoists the base load into
// the loop preheader (after the initial `sltu`/`beqz`) and strength-reduces it
// to the retail 0x180 induction pointer.  Declaring pGroup_tbl before the loop
// hoists the load above the guard (9 words off); do-while and early-return
// forms shrink the function to 112 B.  Verified byte-exact.

struct MODEL_PART {
    char pad[0x28];
    unsigned char m28;
    char tail[0x50 - 0x29];
};

struct MODEL_GROUP {
    char pad[0x14];
    void *p14;
    char tail[0x180 - 0x18];
};

class classMODEL {
public:
    char pad[0x78];
    MODEL_PART *mParts;
    MODEL_GROUP *mGroups;
};

unsigned int PHYSICS_get_total_vertex_num(classMODEL *pModel,
                                             unsigned int jnt_no)
{
    unsigned int vertex_num = 0;
    unsigned int parts_no;
    unsigned short count = *(unsigned short *)((char *)pModel + 0x68);
    for (parts_no = 0; parts_no < count; parts_no++) {
        char *pGroup_tbl = (char *)pModel->mGroups + parts_no * 0x180;
        if (pModel->mParts[parts_no].m28 & 0x80) {
            char *p = *(char **)(pGroup_tbl + 0x14);
            char *q = *(char **)p;
            if ((*(unsigned char *)(*(char **)(q + 0x10)) >> 2)
                == jnt_no) {
                vertex_num = *(unsigned short *)q;
                break;
            }
        }
    }
    return vertex_num;
}
