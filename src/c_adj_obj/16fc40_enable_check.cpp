// Recovered from c_adj_obj.cpp: enable_check at 0x16fc40, 168 bytes.
// small thread clean C: early-return chain

#ifndef RECOVERED_ENABLE_CHECK_CPP
#define RECOVERED_ENABLE_CHECK_CPP

// enable_check  0x16fc40  (168 bytes)  from c_adj_obj.cpp
// The ADJ_OBJ embedded at +0x280 of pOther, or 0 when it may not be used
// against pAdj_obj.

class classOBJ_MODEL;

class classADJ_OBJ {
public:
    unsigned char m0;
    signed char m1;
    char pad2[2];
    int m4;
    classOBJ_MODEL *pModel;
    unsigned int flag;
};

class classOBJ_MODEL {
public:
    unsigned char mBe_flag;
    unsigned char mType;
    unsigned char pad2[0x27e];
    classADJ_OBJ adj;
};

classADJ_OBJ *enable_check(classADJ_OBJ *pAdj_obj, classOBJ_MODEL *pOther)
{
    classADJ_OBJ *pAdj_other = &pOther->adj;

    if (!pAdj_other->pModel)
        return 0;
    if (!pOther->mBe_flag || pAdj_obj->pModel == pOther || !pAdj_other->m1 ||
        !pAdj_other->m4 || (pAdj_other->flag & 1))
        return 0;
    if (pAdj_obj->pModel->mType == 20 && (pAdj_other->flag & 0x1000))
        return 0;
    if (pAdj_obj->pModel && pAdj_obj->pModel->mType == 0 && (pAdj_other->flag & 0x800))
        return 0;
    return pAdj_other;
}

#endif
