// RIGIDBODY_box_init  0x32e900  (112 bytes)  from c_rigidbody.cpp
// Initialises a box rigid body from its specific gravity sg and half-extents
// x/y/z: mass-like term at m0, then the three diagonal inertia terms and a
// zero off-diagonal tail.
//
//   pRigid->m0  = x * y * z * sg * 8.0f;
//   inertia     = pRigid->m0 * 4.0f / 12.0f;
//   pRigid->m10 = inertia * (y*y + z*z);
//   pRigid->m14 = inertia * (z*z + x*x);
//   pRigid->m18 = inertia * (x*x + y*y);
//   pRigid->m1c = 0.0f;
//
// The volume product must be written left-to-right as `x * y * z * sg * 8.0f`
// (or with the whole product parenthesised): that orders retail's y*z, *x,
// *sg, then *8 chain and materialises 8.0 only after the product.  Putting
// `8.0f` or `sg * 8.0f` first hoists the FP constants and is eight words off.
// Verified byte-exact.

class classRIGIDBODY {
public:
    float m0;
    char pad0c[0xc];
    float m10;
    float m14;
    float m18;
    float m1c;
};

extern void RIGIDBODY_box_init(classRIGIDBODY *pRigid, float sg,
                               float x, float y, float z);

void RIGIDBODY_box_init(classRIGIDBODY *pRigid, float sg,
                        float x, float y, float z)
{
    pRigid->m0 = x * y * z * sg * 8.0f;
    float inertia = pRigid->m0 * 4.0f / 12.0f;
    pRigid->m10 = inertia * (y * y + z * z);
    pRigid->m14 = inertia * (z * z + x * x);
    pRigid->m18 = inertia * (x * x + y * y);
    pRigid->m1c = 0.0f;
}
