// kill_req  0x248e50  (136 bytes)  from c_emnpc_core.cpp
// classEMNPC_CORE::kill_req.  Rejects the request while either death flag is
// already set, then dispatches on the state byte at +0x4c8: state 0 sets both
// flags, state 1 sets one flag and the -1 short, state 2 returns 0; every
// state (including 0/1) otherwise returns 1.
//
// Cases are listed 0, 1, 2 so MWCC's reverse-order dispatch becomes retail's
// 2, 1, 0 chain.

class classEMNPC_CORE {
public:
    char pad0[0x382];
    short m382;
    char pad1[0x4c8 - 0x384];
    signed char m4c8;
    char pad2[0x74f - 0x4c9];
    signed char m74f;
    char pad3[0x7c6 - 0x750];
    signed char m7c6;

    int kill_req();
};

int classEMNPC_CORE::kill_req()
{
    if (m74f != 0 || m7c6 != 0) {
        return 0;
    }
    switch (m4c8) {
    case 0:
        m74f = 48;
        m7c6 = 1;
        break;
    case 1:
        m74f = 48;
        m382 = -1;
        break;
    case 2:
        return 0;
    }
    return 1;
}
