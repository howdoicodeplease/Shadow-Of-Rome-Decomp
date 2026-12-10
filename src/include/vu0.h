// VU0 / EE quadword vector helpers.
//
// The retail game used Sony's VU0 library, whose helpers are inline assembly.
// The PS2 build reproduces them with EE inline asm so the code matches
// byte for byte. Define VU0_PORTABLE to get plain C versions instead, for a
// non-PS2 (PC) build; the game code calling these helpers does not change.
//
// sceVu0CopyVector: verified against retail in ten functions (see
// experiments/vu0-trial). It must stay one volatile asm block with an
// allocated temporary: a fixed-register block or two separate asm
// statements produce different register allocation and scheduling.

#ifndef RECOVERED_VU0_H
#define RECOVERED_VU0_H

typedef float sceVu0FVECTOR[4] __attribute__((aligned(16)));
typedef int sceVu0IVECTOR[4] __attribute__((aligned(16)));
typedef float sceVu0FMATRIX[4][4] __attribute__((aligned(16)));

// Library functions linked from Sony's libvu0. The retail ELF has no DWARF
// for them; each was identified from its VU0 code, and its retail address is
// passed to the linker with --defsym (scaffold.py does this automatically):
//   0x103000 ApplyMatrix     0x103030 MulMatrix       0x103078 OuterProduct
//   0x103098 InnerProduct    0x1030c0 Normalize       0x103100 TransposeMatrix
//   0x103148 InversMatrix    0x1031b8 DivVector       0x1031f8 InterVector
//   0x103220 AddVector       0x103238 SubVector       0x103250 MulVector
//   0x103268 ScaleVector     0x103280 TransMatrix     0x1032f8 FTOI0Vector
//   0x103328 UnitMatrix      0x1033c8 RotMatrixZ      0x103470 RotMatrixX
//   0x103518 RotMatrixY      0x103638 RotMatrix       0x103b00 RotTransPers
//   0x103b48 CopyVectorXYZ   0x103b68 InterVectorXYZ  0x103b98 ScaleVectorXYZ
// RotMatrixX/Y/Z are confirmed by Vu0_make_matrix_XYZF, which calls them in
// X, Y, Z order. The others follow from their instructions.
#ifdef __cplusplus
extern "C" {
#endif
void sceVu0ApplyMatrix(float* v0, float (*m0)[4], float* v1);
void sceVu0MulMatrix(float (*m0)[4], float (*m1)[4], float (*m2)[4]);
void sceVu0OuterProduct(float* v0, float* v1, float* v2);
float sceVu0InnerProduct(float* v0, float* v1);
void sceVu0Normalize(float* v0, float* v1);
void sceVu0TransposeMatrix(float (*m0)[4], float (*m1)[4]);
void sceVu0InversMatrix(float (*m0)[4], float (*m1)[4]);
void sceVu0DivVector(float* v0, float* v1, float q);
void sceVu0InterVector(float* v0, float* v1, float* v2, float t);
void sceVu0AddVector(float* v0, float* v1, float* v2);
void sceVu0SubVector(float* v0, float* v1, float* v2);
void sceVu0MulVector(float* v0, float* v1, float* v2);
void sceVu0ScaleVector(float* v0, float* v1, float t);
void sceVu0TransMatrix(float (*m0)[4], float (*m1)[4], float* tv);
void sceVu0FTOI0Vector(int* v0, float* v1);
void sceVu0UnitMatrix(float (*m0)[4]);
void sceVu0RotMatrixZ(float (*m0)[4], float (*m1)[4], float rz);
void sceVu0RotMatrixX(float (*m0)[4], float (*m1)[4], float rx);
void sceVu0RotMatrixY(float (*m0)[4], float (*m1)[4], float ry);
void sceVu0RotMatrix(float (*m0)[4], float (*m1)[4], float* rot);
int sceVu0RotTransPers(int* v0, float (*m0)[4], float* v1, int mode);
void sceVu0CopyVectorXYZ(float* v0, float* v1);
void sceVu0InterVectorXYZ(float* v0, float* v1, float* v2, float t);
void sceVu0ScaleVectorXYZ(float* v0, float* v1, float t);
#ifdef __cplusplus
}
#endif

inline void sceVu0CopyVector(float* v0, const float* v1)
{
#ifdef VU0_PORTABLE
    v0[0] = v1[0];
    v0[1] = v1[1];
    v0[2] = v1[2];
    v0[3] = v1[3];
#else
    __int128 t;
    asm volatile("lq %0,0(%2)\n\tsq %0,0(%1)" : "=&r"(t) : "r"(v0), "r"(v1));
#endif
}

// Inline VU0 macro-mode vector add and subtract: v0 = v1 + v2 and
// v0 = v1 - v2 on all four lanes, through vf1, vf2 and vf3. The retail code
// inlines these (lqc2 vf1; lqc2 vf2; vadd/vsub.xyzw vf3; sqc2 vf3) instead of
// calling libvu0's sceVu0AddVector/sceVu0SubVector. Added by the group2
// session; first verified in Get_Child_Door_position (0x2991c0).
inline void Vu0AddVector(float* v0, const float* v1, const float* v2)
{
#ifdef VU0_PORTABLE
    v0[0] = v1[0] + v2[0];
    v0[1] = v1[1] + v2[1];
    v0[2] = v1[2] + v2[2];
    v0[3] = v1[3] + v2[3];
#else
    asm volatile("lqc2 vf1,0(%1)\n\tlqc2 vf2,0(%2)\n\tvadd.xyzw vf3,vf1,vf2\n\tsqc2 vf3,0(%0)"
                 : : "r"(v0), "r"(v1), "r"(v2) : "memory");
#endif
}

inline void Vu0SubVector(float* v0, const float* v1, const float* v2)
{
#ifdef VU0_PORTABLE
    v0[0] = v1[0] - v2[0];
    v0[1] = v1[1] - v2[1];
    v0[2] = v1[2] - v2[2];
    v0[3] = v1[3] - v2[3];
#else
    asm volatile("lqc2 vf1,0(%1)\n\tlqc2 vf2,0(%2)\n\tvsub.xyzw vf3,vf1,vf2\n\tsqc2 vf3,0(%0)"
                 : : "r"(v0), "r"(v1), "r"(v2) : "memory");
#endif
}

// sceVu0CopyMatrix: m0 = m1, four quadwords through one temporary, as one
// volatile block (lq/sq per row, like sceVu0CopyVector). Added by the group3
// session; first verified in calc_efc_set_connect_mat (0x177740).
inline void sceVu0CopyMatrix(float (*m0)[4], const float (*m1)[4])
{
#ifdef VU0_PORTABLE
    for (int i = 0; i < 4; i++) {
        m0[i][0] = m1[i][0];
        m0[i][1] = m1[i][1];
        m0[i][2] = m1[i][2];
        m0[i][3] = m1[i][3];
    }
#else
    __int128 t;
    asm volatile("lq %0,0(%2)\n\tsq %0,0(%1)\n\tlq %0,16(%2)\n\tsq %0,16(%1)\n\t"
                 "lq %0,32(%2)\n\tsq %0,32(%1)\n\tlq %0,48(%2)\n\tsq %0,48(%1)"
                 : "=&r"(t) : "r"(m0), "r"(m1));
#endif
}

// Vu0CopyVector: the same lq/sq copy as sceVu0CopyVector, but with the
// destination pointer as a read-write ("+r") operand. That changes MWCC's
// register choice: the destination gets the register allocated first and
// the quadword temporary the next one. Use it where sceVu0CopyVector builds
// with those two registers swapped. Added by the group3 session; first
// verified in WepTorch_SE_Controler (0x229bf0) and move_particle (0x1ed1e0).
inline void Vu0CopyVector(float* v0, const float* v1)
{
#ifdef VU0_PORTABLE
    v0[0] = v1[0];
    v0[1] = v1[1];
    v0[2] = v1[2];
    v0[3] = v1[3];
#else
    __int128 t;
    asm volatile("lq %0,0(%2)\n\tsq %0,0(%1)" : "=&r"(t), "+r"(v0) : "r"(v1));
#endif
}

// Vu0CopyVectorMove: the same lq/sq copy, with the temporary passed as an
// input operand of a 64-bit type and never initialised. MWCC then gives the
// temporary its own register and copies it with "move v0,sN" just before the
// lq, which is the rare pattern some retail copies show (an extra saved
// register and a move before the lq). Added by the group3 session; first
// verified in Set_mat_package_effect (0x1908c0).
inline void Vu0CopyVectorMove(float* v0, const float* v1)
{
#ifdef VU0_PORTABLE
    v0[0] = v1[0];
    v0[1] = v1[1];
    v0[2] = v1[2];
    v0[3] = v1[3];
#else
    long t;
    asm volatile("lq %2,0(%1)\n\tsq %2,0(%0)" : : "r"(v0), "r"(v1), "r"(t));
#endif
}

// Vu0CopyVectorMoveI: Vu0CopyVectorMove with an int temporary. MWCC then
// keeps the never-set temporary in a 4-byte stack slot and reloads it with
// "lw tN,off(sp)" before the lq, the pattern in the c_adj_scr_man model
// builders. Added by the group1 session; first verified in
// classADJ_SCR_MAN::add_cube_model (0x145960).
inline void Vu0CopyVectorMoveI(float* v0, const float* v1)
{
#ifdef VU0_PORTABLE
    v0[0] = v1[0];
    v0[1] = v1[1];
    v0[2] = v1[2];
    v0[3] = v1[3];
#else
    int t;
    asm volatile("lq %2,0(%1)\n\tsq %2,0(%0)" : : "r"(v0), "r"(v1), "r"(t));
#endif
}

// Vu0CopyMatrixMove: the sceVu0CopyMatrix copy with the temporary passed as
// an uninitialised 64-bit input, like Vu0CopyVectorMove. MWCC then gives the
// temporary a saved register of its own and copies it with "move tN,sN"
// before the first lq. Added by the group2 session; first verified in
// classMODEL_BASE::init (0x222660).
inline void Vu0CopyMatrixMove(float (*m0)[4], const float (*m1)[4])
{
#ifdef VU0_PORTABLE
    for (int i = 0; i < 4; i++) {
        m0[i][0] = m1[i][0];
        m0[i][1] = m1[i][1];
        m0[i][2] = m1[i][2];
        m0[i][3] = m1[i][3];
    }
#else
    long t;
    asm volatile("lq %2,0(%1)\n\tsq %2,0(%0)\n\tlq %2,16(%1)\n\tsq %2,16(%0)\n\t"
                 "lq %2,32(%1)\n\tsq %2,32(%0)\n\tlq %2,48(%1)\n\tsq %2,48(%0)"
                 : : "r"(m0), "r"(m1), "r"(t));
#endif
}

// Vu0SetUnitRow3: sets row 3 of matrix m to (0, 0, 0, 1) by storing VU0's
// constant register vf0 ("sqc2 vf0,48(m)"), as retail matrix builders do
// after writing rows 0-2. Added by the group3 session; first verified in
// QuaternionToMatrix (0x147640).
inline void Vu0SetUnitRow3(float (*m)[4])
{
#ifdef VU0_PORTABLE
    m[3][0] = 0.0f;
    m[3][1] = 0.0f;
    m[3][2] = 0.0f;
    m[3][3] = 1.0f;
#else
    asm volatile("sqc2 $vf0,48(%0)" : : "r"(m) : "memory");
#endif
}

// Vu0CopyMatrixSrcRW: the sceVu0CopyMatrix copy with the source pointer as a
// read-write ("+r") operand, which makes MWCC allocate the source register
// before the temporary. Use it where sceVu0CopyMatrix builds with those two
// registers swapped. Added by the group3 session; first verified in
// classMOTION_DIFF::hokan (0x23c790).
inline void Vu0CopyMatrixSrcRW(float (*m0)[4], const float (*m1)[4])
{
#ifdef VU0_PORTABLE
    for (int i = 0; i < 4; i++) {
        m0[i][0] = m1[i][0];
        m0[i][1] = m1[i][1];
        m0[i][2] = m1[i][2];
        m0[i][3] = m1[i][3];
    }
#else
    __int128 t;
    asm volatile("lq %0,0(%1)\n\tsq %0,0(%2)\n\tlq %0,16(%1)\n\tsq %0,16(%2)\n\t"
                 "lq %0,32(%1)\n\tsq %0,32(%2)\n\tlq %0,48(%1)\n\tsq %0,48(%2)"
                 : "=&r"(t), "+r"(m1) : "r"(m0));
#endif
}

// Vu0CopyMatrixDstRW: the same lq/sq matrix copy as sceVu0CopyMatrix, with
// the destination pointer as a read-write ("+r") operand, like
// Vu0CopyVector. MWCC then gives the destination the register allocated
// first and the quadword temporary the next one. Added by the group3
// session; first verified in classMOTION_QUATERNION::set (0x23dde0).
inline void Vu0CopyMatrixDstRW(float (*m0)[4], const float (*m1)[4])
{
#ifdef VU0_PORTABLE
    for (int i = 0; i < 4; i++) {
        m0[i][0] = m1[i][0];
        m0[i][1] = m1[i][1];
        m0[i][2] = m1[i][2];
        m0[i][3] = m1[i][3];
    }
#else
    __int128 t;
    asm volatile("lq %0,0(%2)\n\tsq %0,0(%1)\n\tlq %0,16(%2)\n\tsq %0,16(%1)\n\t"
                 "lq %0,32(%2)\n\tsq %0,32(%1)\n\tlq %0,48(%2)\n\tsq %0,48(%1)"
                 : "=&r"(t), "+r"(m0) : "r"(m1));
#endif
}

// Vu0SetVectorXYZ1: sets v to (x, y, z, 1). Stores VU0's constant register
// vf0 (0, 0, 0, 1) first, then the three floats as words through $at
// ("mfc1 $1,fN; nop; sw $1,..."), the sequence the retail code shows.
// The instructions are separated by ';' because MWCC rejects this block
// when they are separated by escaped newlines.
// Added by the group2 session; first verified in
// classEFC11::powder_smoke_init (0x27bf00).
inline void Vu0SetVectorXYZ1(float* v, float x, float y, float z)
{
#ifdef VU0_PORTABLE
    v[0] = x;
    v[1] = y;
    v[2] = z;
    v[3] = 1.0f;
#else
    asm volatile("sqc2 $vf0,0(%0); mfc1 $1,%1; nop; sw $1,0(%0); "
                 "mfc1 $1,%2; nop; sw $1,4(%0); "
                 "mfc1 $1,%3; nop; sw $1,8(%0)"
                 : : "r"(v), "f"(x), "f"(y), "f"(z) : "memory");
#endif
}

// Vu0ViewClipFlag: t = v.w - (m * (v.xyz, 1)) on VU0, returning the MAC
// flag register (vi17): bits 7..4 are the sign flags of t.x, t.y, t.z, t.w
// and bits 3..0 their zero flags. Callers test (flag & 0xf0) to see whether
// a sphere (centre v.xyz, radius v.w) leaves the view volume in m. Fixed
// registers vf1-vf4, vf8-vf10 as in retail. Added by the group2 session;
// first verified in classWEAPON_SUPPLY::weapon_supply_wood_box (0x37c710).
inline int Vu0ViewClipFlag(float (*m)[4], const float* v)
{
#ifdef VU0_PORTABLE
    int flag = 0;
    for (int i = 0; i < 4; i++) {
        float t = v[3] - (m[0][i] * v[0] + m[1][i] * v[1] + m[2][i] * v[2] + m[3][i]);
        if (t < 0.0f) flag |= 0x80 >> i;
        if (t == 0.0f) flag |= 0x08 >> i;
    }
    return flag;
#else
    int flag;
    asm volatile("vsub.xyzw vf8,vf0,vf0\n\tlqc2 vf9,0(%1)\n\t"
                 "lqc2 vf1,0(%2)\n\tlqc2 vf2,16(%2)\n\tlqc2 vf3,32(%2)\n\tlqc2 vf4,48(%2)\n\t"
                 "vaddaw.xyzw ACC,vf8,vf9w\n\tvmsubax.xyzw ACC,vf1,vf9x\n\t"
                 "vmsubay.xyzw ACC,vf2,vf9y\n\tvmsubaz.xyzw ACC,vf3,vf9z\n\t"
                 "vmsubw.xyzw vf10,vf4,vf0w\n\tvnop\n\tvnop\n\tvnop\n\tvnop\n\t"
                 "cfc2 %0,$vi17"
                 : "=r"(flag) : "r"(v), "r"(m));
    return flag;
#endif
}

// Vu0ViewClipFlagNeg: Vu0ViewClipFlag with vsubaw instead of vaddaw, so
// t = -v.w - (m * (v.xyz, 1)). Callers test (flag & 0xf0) the same way.
// Same fixed registers. Added by the group3 session; first verified in
// em2e_set_bird (0x3730c0).
inline int Vu0ViewClipFlagNeg(float (*m)[4], const float* v)
{
#ifdef VU0_PORTABLE
    int flag = 0;
    for (int i = 0; i < 4; i++) {
        float t = -v[3] - (m[0][i] * v[0] + m[1][i] * v[1] + m[2][i] * v[2] + m[3][i]);
        if (t < 0.0f) flag |= 0x80 >> i;
        if (t == 0.0f) flag |= 0x08 >> i;
    }
    return flag;
#else
    int flag;
    asm volatile("vsub.xyzw vf8,vf0,vf0\n\tlqc2 vf9,0(%1)\n\t"
                 "lqc2 vf1,0(%2)\n\tlqc2 vf2,16(%2)\n\tlqc2 vf3,32(%2)\n\tlqc2 vf4,48(%2)\n\t"
                 "vsubaw.xyzw ACC,vf8,vf9w\n\tvmsubax.xyzw ACC,vf1,vf9x\n\t"
                 "vmsubay.xyzw ACC,vf2,vf9y\n\tvmsubaz.xyzw ACC,vf3,vf9z\n\t"
                 "vmsubw.xyzw vf10,vf4,vf0w\n\tvnop\n\tvnop\n\tvnop\n\tvnop\n\t"
                 "cfc2 %0,$vi17"
                 : "=r"(flag) : "r"(v), "r"(m));
    return flag;
#endif
}

// Vu0ViewClipFlag5: Vu0ViewClipFlag with five vnops before the cfc2 instead
// of four. Same test, same fixed registers; use it where retail shows the
// fifth vnop. Added by the fable session; first verified in
// classSHADOW::shadowmap_draw (0x3c1be0).
inline int Vu0ViewClipFlag5(float (*m)[4], const float* v)
{
#ifdef VU0_PORTABLE
    int flag = 0;
    for (int i = 0; i < 4; i++) {
        float t = v[3] - (m[0][i] * v[0] + m[1][i] * v[1] + m[2][i] * v[2] + m[3][i]);
        if (t < 0.0f) flag |= 0x80 >> i;
        if (t == 0.0f) flag |= 0x08 >> i;
    }
    return flag;
#else
    int flag;
    asm volatile("vsub.xyzw vf8,vf0,vf0\n\tlqc2 vf9,0(%1)\n\t"
                 "lqc2 vf1,0(%2)\n\tlqc2 vf2,16(%2)\n\tlqc2 vf3,32(%2)\n\tlqc2 vf4,48(%2)\n\t"
                 "vaddaw.xyzw ACC,vf8,vf9w\n\tvmsubax.xyzw ACC,vf1,vf9x\n\t"
                 "vmsubay.xyzw ACC,vf2,vf9y\n\tvmsubaz.xyzw ACC,vf3,vf9z\n\t"
                 "vmsubw.xyzw vf10,vf4,vf0w\n\tvnop\n\tvnop\n\tvnop\n\tvnop\n\tvnop\n\t"
                 "cfc2 %0,$vi17"
                 : "=r"(flag) : "r"(v), "r"(m));
    return flag;
#endif
}

// Vu0ClipW2At64: VU0 clip test of two homogeneous points that sit at byte
// offset 64 of a and b (the fifth quadword of an 80-byte scissor Node).
// Runs vclipw.xyz on each (vf10, vf11), five vnops, and returns the clipping
// flag register vi18: bits 5..0 are the flags of b, bits 11..6 those of a.
// The offset is fixed in the lqc2: passing &node->m40 costs an addiu per
// pointer. Approved by saeid on 2026-12-07; first verified in
// ScissorTriangle (0x1306d0).
inline int Vu0ClipW2At64(const void* a, const void* b)
{
#ifdef VU0_PORTABLE
    int flag = 0;
    const float* p[2] = { (const float*)((const char*)a + 64), (const float*)((const char*)b + 64) };
    for (int k = 0; k < 2; k++) {
        float w = p[k][3]; if (w < 0.0f) w = -w;
        int f = 0;
        for (int c = 0; c < 3; c++) {
            if (p[k][c] > w) f |= 1 << (c * 2);
            if (p[k][c] < -w) f |= 2 << (c * 2);
        }
        flag = (flag << 6) | f;
    }
    return flag;
#else
    int flag;
    asm volatile("lqc2 vf10,64(%1)\n\tlqc2 vf11,64(%2)\n\t"
                 "vclipw.xyz vf10xyz,vf10w\n\tvclipw.xyz vf11xyz,vf11w\n\t"
                 "vnop\n\tvnop\n\tvnop\n\tvnop\n\tvnop\n\t"
                 "cfc2 %0,$vi18"
                 : "=r"(flag) : "r"(a), "r"(b));
    return flag;
#endif
}

// Vu0ApplyMatrixKeepW: v0.xyz = m * (v1.xyz, 1) and v0.w = v1.w, through
// vf1-vf5 (vmulax/vmadday/vmaddaz/vmaddw.xyz, three vnops, sqc2 vf1). Added
// by the group3 session; first verified in classMIMESEQ::move_update
// (0x31b520).
inline void Vu0ApplyMatrixKeepW(float* v0, float (*m)[4], const float* v1)
{
#ifdef VU0_PORTABLE
    float x = v1[0], y = v1[1], z = v1[2], w = v1[3];
    for (int i = 0; i < 3; i++)
        v0[i] = m[0][i] * x + m[1][i] * y + m[2][i] * z + m[3][i];
    v0[3] = w;
#else
    asm volatile("lqc2 vf1,0(%2)\n\t"
                 "lqc2 vf2,0(%1)\n\tlqc2 vf3,16(%1)\n\tlqc2 vf4,32(%1)\n\tlqc2 vf5,48(%1)\n\t"
                 "vmulax.xyzw ACC,vf2,vf1x\n\tvmadday.xyzw ACC,vf3,vf1y\n\t"
                 "vmaddaz.xyzw ACC,vf4,vf1z\n\tvmaddw.xyz vf1,vf5,vf0w\n\t"
                 "vnop\n\tvnop\n\tvnop\n\tsqc2 vf1,0(%0)"
                 : : "r"(v0), "r"(m), "r"(v1) : "memory");
#endif
}

// Vu0CopyVectorSched: a quadword copy written as two separate non-volatile
// asm statements (lq, then sq). MWCC may then schedule the lq early, keep
// each address in its own register and use a new temporary per copy, which
// is what some retail row copies show; sceVu0CopyVector keeps lq and sq
// together. Added by the group3 session; first verified in
// classMIMESEQ::move_update (0x31b520).
inline void Vu0CopyVectorSched(float* v0, const float* v1)
{
#ifdef VU0_PORTABLE
    v0[0] = v1[0];
    v0[1] = v1[1];
    v0[2] = v1[2];
    v0[3] = v1[3];
#else
    __int128 t;
    asm("lq %0,0(%1)" : "=r"(t) : "r"(v1));
    asm("sq %0,0(%1)" : : "r"(t), "r"(v0));
#endif
}

// Vu0CopyVectorMoveW: Vu0CopyVectorMove with a 32-bit (int) uninitialised
// temporary. When MWCC has no saved register left for it, the temporary
// lives on the stack and retail shows a dead "lw tN,OFF(sp)" before the lq
// (an ld for the 64-bit Vu0CopyVectorMove); with a free saved register it is
// the same "move tN,sN". Added by the group2 session; first verified in
// classSHADOW_CTRL::move_infinite (0x3f2940).
inline void Vu0CopyVectorMoveW(float* v0, const float* v1)
{
#ifdef VU0_PORTABLE
    v0[0] = v1[0];
    v0[1] = v1[1];
    v0[2] = v1[2];
    v0[3] = v1[3];
#else
    int t;
    asm volatile("lq %2,0(%1)\n\tsq %2,0(%0)" : : "r"(v0), "r"(v1), "r"(t));
#endif
}

// Vu0CopyMatrixMoveW: Vu0CopyMatrixMove with a 32-bit (int) uninitialised
// temporary, the matrix form of Vu0CopyVectorMoveW. With a free saved
// register retail shows "move tN,sN" before the first lq; with none, a dead
// "lw tN,OFF(sp)". Added by the group3 session; first verified in
// classMOTION_BASE::fall_down (0x23b240).
inline void Vu0CopyMatrixMoveW(float (*m0)[4], const float (*m1)[4])
{
#ifdef VU0_PORTABLE
    for (int i = 0; i < 4; i++) {
        m0[i][0] = m1[i][0];
        m0[i][1] = m1[i][1];
        m0[i][2] = m1[i][2];
        m0[i][3] = m1[i][3];
    }
#else
    int t;
    asm volatile("lq %2,0(%1)\n\tsq %2,0(%0)\n\tlq %2,16(%1)\n\tsq %2,16(%0)\n\t"
                 "lq %2,32(%1)\n\tsq %2,32(%0)\n\tlq %2,48(%1)\n\tsq %2,48(%0)"
                 : : "r"(m0), "r"(m1), "r"(t));
#endif
}

// Vu0IntToFloat: (float)x as an inline mtc1 + cvt.s.w on one FPU register.
// Retail passes int-to-float call arguments this way ("mtc1 sN,$f12;
// cvt.s.w $f12,$f12"); a C cast converts through $f0 instead. Being
// asm volatile it also switches off MWCC's cross-block load CSE for the
// whole calling function, and sign-extend removal and zero sharing in its
// own block (fields reloaded, andi after lhu, mtc1 zero per 0.0f store).
// MWCC rejects the "=f" operand when the two instructions are split with a
// newline escape, so they are joined with "; ". Added by the group3
// session; verified in Em_control_code_cmd_prog (0x2376d0) and
// draw_tag_make (0x133960).
inline float Vu0IntToFloat(int x)
{
#ifdef VU0_PORTABLE
    return (float)x;
#else
    float f;
    asm volatile("mtc1 %1,%0; cvt.s.w %0,%0" : "=f"(f) : "r"(x));
    return f;
#endif
}

// Vu0FloatToInt: (int)f as an inline cvt.w.s + mfc1 that converts f in its
// own FPU register. Retail converts some values in place ("cvt.w.s f3,f3;
// mfc1 v0,f3") where a C cast goes through a fresh register. Being asm
// volatile it poisons its block and the function's load CSE like
// Vu0IntToFloat. Added by the group3 session; verified in floor_hit_ctrl
// (0x1bb360).
inline int Vu0FloatToInt(float f)
{
#ifdef VU0_PORTABLE
    return (int)f;
#else
    int x;
    asm volatile("cvt.w.s %1,%1; mfc1 %0,%1" : "=r"(x), "+f"(f));
    return x;
#endif
}

// Vu0Max3 / Vu0Min3: the largest / smallest of three floats with the R5900
// FPU max.s / min.s instructions ("max.s fd,fa,fb; max.s fd,fd,fc"), which
// MWCC never emits from C (ternaries, if-assigns, >?/<?, pragmas and fmaxf
// all fail). The arguments are pointers so the three loads happen in source
// order before the asm (inline-call arguments are evaluated right to left).
// Approved by saeid on 2026-12-06; verified in poly_far_check_1 (0x153050).
inline float Vu0Max3(const float* v0, const float* v1, const float* v2)
{
    float a = *v0;
    float b = *v1;
    float c = *v2;
#ifdef VU0_PORTABLE
    float r = a > b ? a : b;
    return r > c ? r : c;
#else
    float r;
    asm volatile("max.s %0,%1,%2; max.s %0,%0,%3" : "=&f"(r) : "f"(a), "f"(b), "f"(c));
    return r;
#endif
}

inline float Vu0Min3(const float* v0, const float* v1, const float* v2)
{
    float a = *v0;
    float b = *v1;
    float c = *v2;
#ifdef VU0_PORTABLE
    float r = a < b ? a : b;
    return r < c ? r : c;
#else
    float r;
    asm volatile("min.s %0,%1,%2; min.s %0,%0,%3" : "=&f"(r) : "f"(a), "f"(b), "f"(c));
    return r;
#endif
}


// EeSyncEi: `sync; ei`, the end of an interrupt callback (the Sony SDK's
// inline-asm EI sequence). EeBreak: `break 0`, the trap the CMS stack
// underflow assert emits; CodeWarrior inline asm has no `break` mnemonic,
// so it is written as its instruction word.
// Approved by saeid on 2026-12-07; used by the _CpCB_* callbacks,
// vsync_callback and the Cms_* send-data functions.
inline void EeSyncEi()
{
#ifndef VU0_PORTABLE
    asm volatile("sync");
    asm volatile("ei");
#endif
}

// EeBreak is a macro, not an inline: the asm statement has to sit in the
// calling function itself, as it did in the original. An inline wrapper
// lets CodeWarrior rotate the caller's loops differently (Cms_SysReset
// 0x281730 grew by 8 bytes).
#ifdef VU0_PORTABLE
#define EeBreak() ((void)0)
#else
#define EeBreak() asm(".word 0x0000000d")
#endif

// Vu0RotTransPersClipZofs: the body of Vu0_rot_trans_pers_NClip_Zofs
// (calc.cpp 0x132c60). On VU0: p = pers * (v1.xyz, 1); Q = 1 / p.w;
// zt.zw = p.zw + zmat[2].zw * zofs; s.xy = p.xy * Q; if divw is set,
// *divw = Q (as float bits) and s.z = zt.z / zt.w, else s.z = zt.z * Q;
// s.z = min(s.z, zmax[2]); v0.xy = ftoi4(s.xy), v0.z = ftoi0(s.z).
// Returns the VU0 clip flag register (vi18): bits 0..5 = +x,-x,+y,-y,+z,-z
// of c = m * (v1.xyz, 1) against |c.w|.
// The asm path uses fixed registers and loads pers, zmat and zmax from
// their retail addresses (0x4d3930, 0x4d3a70, 0x498b20), so it must be
// inlined straight into a function whose arguments are still in a0-t0 as
// (v0, v1, m, divw, zofs); the pers/zmat/zmax parameters only feed the
// portable version. Also clobbers v0 ($2) with Q & 0xf, as retail does.
// Approved by saeid on 2026-12-07; added by the tools session, verified in
// Vu0_rot_trans_pers_NClip_Zofs (0x132c60).
inline int Vu0RotTransPersClipZofs(int* v0, const float* v1, float (*m)[4], float* divw, int zofs,
                                   float (*pers)[4], float (*zmat)[4], const float* zmax)
{
#ifdef VU0_PORTABLE
    float p[4], c[4], s[3], q;
    int i, flag = 0;
    for (i = 0; i < 4; i++) {
        p[i] = pers[0][i] * v1[0] + pers[1][i] * v1[1] + pers[2][i] * v1[2] + pers[3][i];
        c[i] = m[0][i] * v1[0] + m[1][i] * v1[1] + m[2][i] * v1[2] + m[3][i];
    }
    q = 1.0f / p[3];
    s[0] = p[0] * q;
    s[1] = p[1] * q;
    {
        float zz = p[2] + zmat[2][2] * (float)zofs;
        float zw = p[3] + zmat[2][3] * (float)zofs;
        if (divw) {
            *divw = q;
            s[2] = zz / zw;
        } else {
            s[2] = zz * q;
        }
    }
    if (s[2] > zmax[2]) s[2] = zmax[2];
    {
        float w = c[3] < 0.0f ? -c[3] : c[3];
        for (i = 0; i < 3; i++) {
            if (c[i] > w) flag |= 1 << (i * 2);
            if (c[i] < -w) flag |= 2 << (i * 2);
        }
    }
    v0[0] = (int)(s[0] * 16.0f);
    v0[1] = (int)(s[1] * 16.0f);
    v0[2] = (int)s[2];
    v0[3] = 0;
    return flag;
#else
    int clip;
    asm volatile(
        "lui $3,0x4d\n\t"
        "lui $2,0x4d\n\t"
        "addiu $3,$3,0x3930\n\t"
        "addiu $2,$2,0x3a70\n\t"
        "prot3w $8,$8\n\t"
        "lqc2 vf9,0($5)\n\t"
        "lqc2 vf1,0($3)\n\t"
        "lqc2 vf2,16($3)\n\t"
        "lqc2 vf3,32($3)\n\t"
        "lqc2 vf4,48($3)\n\t"
        "lui $1,0x4a\n\t"
        "lqc2 vf31,-29920($1)\n\t"
        "qmtc2 $8,vf13\n\t"
        "vmulax.xyzw ACC,vf1,vf9x\n\t"
        "vmadday.xyzw ACC,vf2,vf9y\n\t"
        "vmaddaz.xyzw ACC,vf3,vf9z\n\t"
        "vmaddw.xyzw vf11,vf4,vf0w\n\t"
        "vitof0.xyzw vf13,vf13\n\t"
        "lqc2 vf14,32($2)\n\t"
        "lqc2 vf5,0($6)\n\t"
        "vdiv Q,vf0w,vf11w\n\t"
        "vmaddaz.zw ACC,vf14,vf13z\n\t"
        "vmaddw.zw vf14,vf4,vf0w\n\t"
        "lqc2 vf6,16($6)\n\t"
        "lqc2 vf7,32($6)\n\t"
        "lqc2 vf8,48($6)\n\t"
        "vmulax.xyzw ACC,vf5,vf9x\n\t"
        "vmulq.xyzw vf11,vf11,Q\n\t"
        "cfc2 $2,$vi22\n\t"
        ".set noreorder\n\t"
        "beqz $7,Vu0_rtpz_skip\n\t"
        "nop\n\t"
        "vdiv Q,vf0w,vf14w\n\t"
        "sw $2,0($7)\n\t"
        "nop\n\t"
        "Vu0_rtpz_skip:\n\t"
        ".set reorder\n\t"
        "vmadday.xyzw ACC,vf6,vf9y\n\t"
        "vmaddaz.xyzw ACC,vf7,vf9z\n\t"
        "vmaddw.xyzw vf10,vf8,vf0w\n\t"
        "vnop\n\t"
        "vnop\n\t"
        "vnop\n\t"
        "vmulq.z vf11,vf14,Q\n\t"
        "vnop\n\t"
        "vnop\n\t"
        "vclipw.xyz vf10,vf10w\n\t"
        "vminiz.z vf11,vf11,vf31z\n\t"
        "vftoi4.xy vf12,vf11\n\t"
        "vftoi0.z vf12,vf11\n\t"
        "vnop\n\t"
        "vnop\n\t"
        "cfc2 %0,$vi18\n\t"
        "andi $2,$2,0xf\n\t"
        "sqc2 vf12,0($4)"
        : "=r"(clip)
        :
        : "$1", "$2", "$4", "$5", "$6", "$7", "$8", "memory");
    return clip;
#endif
}

// Vu0Distance: |v1 - v0| over xyz on VU0 (vsub, vmr32/vopmula/vmadd dot
// product into vf6.x, vsqrt). Uses vf1-vf4, vf6, ACC, Q and $1. Approved by
// saeid on 2026-12-07; added by the tools session, verified in Vu0_distance
// (0x132bb0).
inline float Vu0Distance(const float* v0, const float* v1)
{
#ifdef VU0_PORTABLE
    float x = v0[0] - v1[0];
    float y = v0[1] - v1[1];
    float z = v0[2] - v1[2];
    return __builtin_sqrtf(x * x + y * y + z * z);
#else
    float result;
    asm volatile(
        "lqc2 vf1,0(%1)\n\t"
        "lqc2 vf2,0(%2)\n\t"
        "vsub.xyzw vf3,vf1,vf2\n\t"
        "vnop\n\t"
        "vnop\n\t"
        "vnop\n\t"
        "vmr32.xyzw vf4,vf3\n\t"
        "vnop\n\t"
        "vnop\n\t"
        "vnop\n\t"
        "vopmula.xyz ACC,vf4,vf3\n\t"
        "vmadda.xyzw ACC,vf4,vf4\n\t"
        "vmadd.xyzw vf6,vf3,vf3\n\t"
        "vnop\n\t"
        "vnop\n\t"
        "vnop\n\t"
        "vsqrt Q,vf6x\n\t"
        "vwaitq\n\t"
        "cfc2 $1,$vi22\n\t"
        "mtc1 $1,%0"
        : "=f"(result) : "r"(v0), "r"(v1) : "$1");
    return result;
#endif
}

// Vu0VectorLength: |v0| over xyz on VU0, the same sequence as Vu0Distance
// without the subtract. Approved by saeid on 2026-12-07; added by the tools
// session, verified in Vu0_vector_length (0x132c10).
inline float Vu0VectorLength(const float* v0)
{
#ifdef VU0_PORTABLE
    return __builtin_sqrtf(v0[0] * v0[0] + v0[1] * v0[1] + v0[2] * v0[2]);
#else
    float result;
    asm volatile(
        "lqc2 vf3,0(%1)\n\t"
        "vmr32.xyzw vf4,vf3\n\t"
        "vnop\n\t"
        "vnop\n\t"
        "vnop\n\t"
        "vopmula.xyz ACC,vf4,vf3\n\t"
        "vmadda.xyzw ACC,vf4,vf4\n\t"
        "vmadd.xyzw vf6,vf3,vf3\n\t"
        "vnop\n\t"
        "vnop\n\t"
        "vnop\n\t"
        "vsqrt Q,vf6x\n\t"
        "vwaitq\n\t"
        "cfc2 $1,$vi22\n\t"
        "mtc1 $1,%0"
        : "=f"(result) : "r"(v0) : "$1");
    return result;
#endif
}

// Vu0RotTransPersClip: the body of Vu0_rot_trans_pers_NClip (calc.cpp
// 0x132d50). On VU0: p = pers * (v1.xyz, 1); Q = 1 / p.w; if divw is set,
// *divw = Q (as float bits); s.xyz = p.xyz * Q; v0.xy = ftoi4(s.xy),
// v0.z = ftoi0(s.z). Returns the VU0 clip flag register (vi18): bits 0..5 =
// +x,-x,+y,-y,+z,-z of c = m * (v1.xyz, 1) against |c.w|.
// Retail quirk kept: the z clamp (vminiz with zmax[2]) is applied to vf12
// before vf12 is written, so it has no effect on v0; the portable version
// leaves it out. The asm path uses fixed registers and loads pers, m and
// zmax from their retail addresses (0x4d3930, 0x4d38b0, 0x498b10), so it
// must be inlined straight into a function whose arguments are still in
// a0-a2 as (v0, v1, divw); the pers/m/zmax parameters only feed the
// portable version. Also clobbers v0 ($2) with Q & 0xf, as retail does.
// Approved by saeid on 2026-12-07; added by the tools session, verified in
// Vu0_rot_trans_pers_NClip (0x132d50).
inline int Vu0RotTransPersClip(int* v0, const float* v1, float* divw,
                               float (*pers)[4], float (*m)[4], const float* zmax)
{
#ifdef VU0_PORTABLE
    float p[4], c[4], q;
    int i, flag = 0;
    (void)zmax;
    for (i = 0; i < 4; i++) {
        p[i] = pers[0][i] * v1[0] + pers[1][i] * v1[1] + pers[2][i] * v1[2] + pers[3][i];
        c[i] = m[0][i] * v1[0] + m[1][i] * v1[1] + m[2][i] * v1[2] + m[3][i];
    }
    q = 1.0f / p[3];
    if (divw)
        *divw = q;
    {
        float w = c[3] < 0.0f ? -c[3] : c[3];
        for (i = 0; i < 3; i++) {
            if (c[i] > w) flag |= 1 << (i * 2);
            if (c[i] < -w) flag |= 2 << (i * 2);
        }
    }
    v0[0] = (int)(p[0] * q * 16.0f);
    v0[1] = (int)(p[1] * q * 16.0f);
    v0[2] = (int)(p[2] * q);
    v0[3] = 0;
    return flag;
#else
    int clip;
    asm volatile(
        "lui $7,0x4d\n\t"
        "lui $3,0x4d\n\t"
        "addiu $7,$7,0x3930\n\t"
        "addiu $3,$3,0x38b0\n\t"
        "lqc2 vf9,0($5)\n\t"
        "lqc2 vf1,0($7)\n\t"
        "lqc2 vf2,16($7)\n\t"
        "lqc2 vf3,32($7)\n\t"
        "lqc2 vf4,48($7)\n\t"
        "lui $1,0x4a\n\t"
        "lqc2 vf31,-29936($1)\n\t"
        "vmulax.xyzw ACC,vf1,vf9x\n\t"
        "vmadday.xyzw ACC,vf2,vf9y\n\t"
        "vmaddaz.xyzw ACC,vf3,vf9z\n\t"
        "vmaddw.xyzw vf11,vf4,vf0w\n\t"
        "lqc2 vf5,0($3)\n\t"
        "lqc2 vf6,16($3)\n\t"
        "lqc2 vf7,32($3)\n\t"
        "vdiv Q,vf0w,vf11w\n\t"
        "lqc2 vf8,48($3)\n\t"
        "vmulax.xyzw ACC,vf5,vf9x\n\t"
        "vmadday.xyzw ACC,vf6,vf9y\n\t"
        "vmaddaz.xyzw ACC,vf7,vf9z\n\t"
        "vmaddw.xyzw vf10,vf8,vf0w\n\t"
        "vnop\n\t"
        "vnop\n\t"
        ".set noreorder\n\t"
        "vmulq.xyzw vf11,vf11,Q\n\t"
        "beqz $6,Vu0_rtp_skip\n\t"
        "vclipw.xyz vf10,vf10w\n\t"
        "cfc2 $2,$vi22\n\t"
        "sw $2,0($6)\n\t"
        "nop\n\t"
        "Vu0_rtp_skip:\n\t"
        ".set reorder\n\t"
        "vminiz.z vf12z,vf12z,vf31z\n\t"
        "vftoi4.xy vf12xy,vf11xy\n\t"
        "vnop\n\t"
        "vnop\n\t"
        "vftoi0.z vf12z,vf11z\n\t"
        "vnop\n\t"
        "vnop\n\t"
        "cfc2 %0,$vi18\n\t"
        "andi $2,$2,0xf\n\t"
        "sqc2 vf12,0($4)"
        : "=r"(clip)
        :
        : "$1", "$2", "$3", "$4", "$5", "$6", "$7", "memory");
    return clip;
#endif
}

// Vu0SubIntVector: d = a - b on four 32-bit ints with the EE MMI psubw
// (lq at,0(a); lq v0,0(b); psubw at,at,v0; sq at,0(d)). Retail always uses
// at and v0 as the temporaries, so the block names $1 and $2 and declares
// them clobbered; an allocated temporary moves the address registers.
// Added by the group3 session; first verified in
// efc0800_lens_flare_entry (0x1a70c0).
inline void Vu0SubIntVector(int* d, const int* a, const int* b)
{
#ifdef VU0_PORTABLE
    d[0] = a[0] - b[0];
    d[1] = a[1] - b[1];
    d[2] = a[2] - b[2];
    d[3] = a[3] - b[3];
#else
    asm volatile("lq $1,0(%1)\n\tlq $2,0(%2)\n\tpsubw $1,$1,$2\n\tsq $1,0(%0)"
                 : : "r"(d), "r"(a), "r"(b) : "$1", "$2", "memory");
#endif
}

// Vu0CopyVectorInPlace: the lq/sq copy with the source address register
// reused as the temporary (lq v1,0(v1); sq v1,0(v0)), where the other copy
// helpers load into a separate early-clobber or uninitialised temporary.
// The source pointer is a "+r" operand so MWCC knows the register is
// overwritten. Added by the group3 session; first verified in
// Emc_env_com_move_end_check (0x28eba0), with the source read through a
// block-local class pointer.
inline void Vu0CopyVectorInPlace(float* v0, const float* v1)
{
#ifdef VU0_PORTABLE
    v0[0] = v1[0];
    v0[1] = v1[1];
    v0[2] = v1[2];
    v0[3] = v1[3];
#else
    asm volatile("lq %0,0(%0)\n\tsq %0,0(%1)" : "+r"(v1) : "r"(v0) : "memory");
#endif
}


// FpuDistance, FpuVectorLength, FpuNormalize: the calc.cpp FPU versions of
// distance, length and normalize. They use the EE multiply-accumulate
// (mula.s/madda.s/madd.s), which MWCC never emits from C, in $f1-$f4.
// FpuNormalize stores v1 / |v1| (xyz) to v0 and returns |v1|. Approved by
// saeid on 2026-12-07; added by the tools session, verified in Fpu_distance
// (0x132b00), Fpu_vector_length (0x132b40) and Fpu_normalize (0x132b70).
inline float FpuDistance(const float* v0, const float* v1)
{
#ifdef VU0_PORTABLE
    float x = v0[0] - v1[0];
    float y = v0[1] - v1[1];
    float z = v0[2] - v1[2];
    return __builtin_sqrtf(x * x + y * y + z * z);
#else
    float result;
    asm volatile(
        "lwc1 $f1,0(%1)\n\t"
        "lwc1 $f2,0(%2)\n\t"
        "sub.s $f1,$f1,$f2\n\t"
        "lwc1 $f2,4(%1)\n\t"
        "lwc1 $f3,4(%2)\n\t"
        "sub.s $f2,$f2,$f3\n\t"
        "lwc1 $f3,8(%1)\n\t"
        "lwc1 $f4,8(%2)\n\t"
        "sub.s $f3,$f3,$f4\n\t"
        "mula.s $f1,$f1\n\t"
        "madda.s $f2,$f2\n\t"
        "madd.s $f4,$f3,$f3\n\t"
        "sqrt.s %0,$f4"
        : "=f"(result) : "r"(v0), "r"(v1) : "$f1", "$f2", "$f3", "$f4");
    return result;
#endif
}

inline float FpuVectorLength(const float* v0)
{
#ifdef VU0_PORTABLE
    return __builtin_sqrtf(v0[0] * v0[0] + v0[1] * v0[1] + v0[2] * v0[2]);
#else
    float result;
    asm volatile(
        "lwc1 $f1,0(%1)\n\t"
        "lwc1 $f2,4(%1)\n\t"
        "lwc1 $f3,8(%1)\n\t"
        "mula.s $f1,$f1\n\t"
        "madda.s $f2,$f2\n\t"
        "madd.s $f4,$f3,$f3\n\t"
        "sqrt.s %0,$f4"
        : "=f"(result) : "r"(v0) : "$f1", "$f2", "$f3", "$f4");
    return result;
#endif
}

inline float FpuNormalize(float* v0, const float* v1)
{
#ifdef VU0_PORTABLE
    float len = __builtin_sqrtf(v1[0] * v1[0] + v1[1] * v1[1] + v1[2] * v1[2]);
    v0[0] = v1[0] / len;
    v0[1] = v1[1] / len;
    v0[2] = v1[2] / len;
    return len;
#else
    float result;
    asm volatile(
        "lwc1 $f1,0(%2)\n\t"
        "lwc1 $f2,4(%2)\n\t"
        "lwc1 $f3,8(%2)\n\t"
        "mula.s $f1,$f1\n\t"
        "madda.s $f2,$f2\n\t"
        "madd.s $f4,$f3,$f3\n\t"
        "sqrt.s %0,$f4\n\t"
        "div.s $f1,$f1,%0\n\t"
        "div.s $f2,$f2,%0\n\t"
        "div.s $f3,$f3,%0\n\t"
        "swc1 $f1,0(%1)\n\t"
        "swc1 $f2,4(%1)\n\t"
        "swc1 $f3,8(%1)"
        : "=&f"(result) : "r"(v0), "r"(v1) : "$f1", "$f2", "$f3", "$f4", "memory");
    return result;
#endif
}

// Shadow-panel helpers of classSHADOW::shadowpanel_draw (0x3c5dd0), first
// verified there. Added by the fable4 thread, 2026-12-10.
//
// Vu0LoadMatrixVf1: load the four rows of m into vf1-vf4 and leave them
// there (retail keeps them across a sceDmaSync call).
// Vu0ApplyVf1YDiffLoop: for n vectors at v, v = vf1-4 matrix * v in place
// and dy[i] = old y - new y. v, n and dy are advanced as in retail, so they
// are references to block locals. The `.set reorder` line does not change
// the instructions; it ends the scheduling block, so MWCC cannot hoist the
// `lui` of v above the reload of n.
// Vu0ShadowPanelQuad: the four corners of a quad around the segment p0-p1
// lying in the plane with the given normal, half-width scale[0].
// Vu0ScaleMatrixRows: out row i = m row i * v[i]; m is copied to p first
// (retail's `move v0,..` before the row loads).
#ifdef VU0_PORTABLE
static float Vu0PortableMatrix[4][4];
#endif

inline void Vu0LoadMatrixVf1(float (*m)[4])
{
#ifdef VU0_PORTABLE
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            Vu0PortableMatrix[i][j] = m[i][j];
#else
    asm volatile("lqc2 vf1,0(%0)\n\tlqc2 vf2,16(%0)\n\tlqc2 vf3,32(%0)\n\tlqc2 vf4,48(%0)" : : "r"(m));
#endif
}

inline void Vu0ApplyVf1YDiffLoop(float (*&v)[4], int &n, float *&dy)
{
#ifdef VU0_PORTABLE
    do {
        float x = v[0][0], y = v[0][1], z = v[0][2], w = v[0][3];
        for (int j = 0; j < 4; j++)
            v[0][j] = Vu0PortableMatrix[0][j] * x + Vu0PortableMatrix[1][j] * y + Vu0PortableMatrix[2][j] * z + Vu0PortableMatrix[3][j] * w;
        n--;
        dy[0] = y - v[0][1];
        v++;
        dy++;
    } while (n);
#else
    asm volatile(".set reorder\n\t"
                 "lqc2 vf5,0(%1)\n\t"
                 "lwc1 $f1,4(%1)\n"
                 "1:\n\t"
                 "vmulax.xyzw ACC,vf1,vf5x\n\t"
                 "vmadday.xyzw ACC,vf2,vf5y\n\t"
                 "vmaddaz.xyzw ACC,vf3,vf5z\n\t"
                 "vmaddw.xyzw vf6,vf4,vf5w\n\t"
                 "addi %0,%0,-1\n\t"
                 "sqc2 vf6,0(%1)\n\t"
                 "lwc1 $f2,4(%1)\n\t"
                 "sub.s $f2,$f1,$f2\n\t"
                 "swc1 $f2,0(%2)\n\t"
                 "addi %1,%1,16\n\t"
                 "addi %2,%2,4\n\t"
                 "lqc2 vf5,0(%1)\n\t"
                 "lwc1 $f1,4(%1)\n\t"
                 "bne $0,%0,1b"
                 : "+r"(n), "+r"(v), "+r"(dy) : : "$f1", "$f2", "memory");
#endif
}

inline void Vu0ShadowPanelQuad(float (*out)[4], const float *p0, const float *p1, const float *normal, const float *scale)
{
#ifdef VU0_PORTABLE
    float d[4], c[4], q;
    int i;
    for (i = 0; i < 4; i++) d[i] = p1[i] - p0[i];
    c[0] = d[1] * normal[2] - normal[1] * d[2];
    c[1] = d[2] * normal[0] - normal[2] * d[0];
    c[2] = d[0] * normal[1] - normal[0] * d[1];
    c[3] = 0.0f;
    q = 1.0f / __builtin_sqrtf(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
    for (i = 0; i < 4; i++) {
        d[i] = d[i] * scale[0] * q;
        c[i] = c[i] * scale[0] * q;
        out[0][i] = p0[i] - d[i] - c[i];
        out[1][i] = p0[i] - d[i] + c[i];
        out[2][i] = p1[i] + d[i] - c[i];
        out[3][i] = p1[i] + d[i] + c[i];
    }
#else
    asm volatile("lqc2 vf1,0(%0)" : : "r"(p0));
    asm volatile("lqc2 vf2,0(%0)" : : "r"(p1));
    asm volatile("lqc2 vf8,0(%0)" : : "r"(normal));
    asm volatile("vsub.xyzw vf3,vf2,vf1\n\t"
                 "lqc2 vf31,0(%0)\n\t"
                 "vmr32.xyzw vf4,vf3\n\t"
                 "vopmula.xyz ACC,vf3,vf8\n\t"
                 "vopmsub.xyz vf9,vf8,vf3\n\t"
                 "vnop\n\t"
                 "vopmula.xyz ACC,vf4,vf3\n\t"
                 "vmadda.xyzw ACC,vf4,vf4\n\t"
                 "vmadd.xyzw vf5,vf3,vf3\n\t"
                 "vmulx.xyzw vf3,vf3,vf31x\n\t"
                 "vmulx.xyzw vf9,vf9,vf31x\n\t"
                 "vrsqrt Q,vf0w,vf5x\n\t"
                 "vwaitq\n\t"
                 "vmulq.xyzw vf3,vf3,Q\n\t"
                 "vmulq.xyzw vf9,vf9,Q\n\t"
                 "vsub.xyzw vf12,vf1,vf3\n\t"
                 "vsub.xyzw vf13,vf1,vf3\n\t"
                 "vadd.xyzw vf14,vf2,vf3\n\t"
                 "vadd.xyzw vf15,vf2,vf3\n\t"
                 "vsub.xyzw vf12,vf12,vf9\n\t"
                 "vadd.xyzw vf13,vf13,vf9\n\t"
                 "vsub.xyzw vf14,vf14,vf9\n\t"
                 "vadd.xyzw vf15,vf15,vf9\n\t"
                 "sqc2 vf12,0(%1)\n\t"
                 "sqc2 vf13,16(%1)\n\t"
                 "sqc2 vf14,32(%1)\n\t"
                 "sqc2 vf15,48(%1)"
                 : : "r"(scale), "r"(out) : "memory");
#endif
}

template <class T>
inline void Vu0ScaleMatrixRows(float (*out)[4], float (*m)[4], const float *v, T *&p)
{
#ifdef VU0_PORTABLE
    p = (T *)m;
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            out[i][j] = m[i][j] * v[i];
#else
    asm volatile("lqc2 vf5,0(%0)" : : "r"(v));
    p = (T *)m;
    asm volatile("lqc2 vf1,0(%0)\n\tlqc2 vf2,16(%0)\n\tlqc2 vf3,32(%0)\n\tlqc2 vf4,48(%0)" : : "r"(p));
    asm volatile("vmulx.xyzw vf1,vf1,vf5x\n\t"
                 "vmuly.xyzw vf2,vf2,vf5y\n\t"
                 "vmulz.xyzw vf3,vf3,vf5z\n\t"
                 "vmulw.xyzw vf4,vf4,vf5w\n\t"
                 "sqc2 vf1,0(%0)\n\t"
                 "sqc2 vf2,16(%0)\n\t"
                 "sqc2 vf3,32(%0)\n\t"
                 "sqc2 vf4,48(%0)"
                 : : "r"(out) : "memory");
#endif
}

#endif
