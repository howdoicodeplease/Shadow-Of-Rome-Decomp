// Recovered from c_chain.cpp: set_state at 0x327920, 184 bytes.

#ifndef RECOVERED_SET_STATE_CPP
#define RECOVERED_SET_STATE_CPP

// Sibling clone of kill_req (0x248e50) onto set_state (0x327920) by tools/siblings.py.
// Calls, globals and immediates were mapped from the aligned retail code;
// check the substitutions (README.md) before trusting names.

// set_state  0x248e50  (136 bytes)  from c_emnpc_core.cpp
// classCHAIN::set_state.  Rejects the request while either death flag is
// already set, then dispatches on the state byte at +0x4c8: state 0 sets both
// flags, state 1 sets one flag and the -1 short, state 2 returns 0; every
// state (including 0/1) otherwise returns 1.
//
// Cases are listed 0, 1, 2 so MWCC's reverse-order dispatch becomes retail's
// 2, 1, 0 chain.

class classCHAIN {
public:
    enum CHAIN_STATE { STATE0, STATE1, STATE2, STATE3, STATE4 };
    unsigned char mBit0 : 1;            // +0x0
    unsigned char mBit1 : 1;
    unsigned char mBit2 : 1;
    unsigned char mBit3 : 1;
    char pad1[3];
    short m4;                           // +0x4
    short m6;                           // +0x6

    void set_state(CHAIN_STATE state, int value);
};

void classCHAIN::set_state(CHAIN_STATE state, int value)
{
    switch ((unsigned char)state) {
    case 0:
        mBit2 = value;
        break;
    case 1:
        m4 = value;
        break;
    case 2:
        mBit1 = value;
        break;
    case 3:
        mBit3 = value;
        break;
    case 4:
        m6 = value;
        break;
    }
}

#endif
