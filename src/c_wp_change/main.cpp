#ifndef RECOVERED_C_WP_CHANGE_MAIN_CPP
#define RECOVERED_C_WP_CHANGE_MAIN_CPP

// Partial declaration: the recovered member functions only. The
// retail data members of classWP_CHANGE are not reconstructed here,
// because none of these functions touches one.
class classWP_CHANGE {
public:
    int main();
};

// Recovered from c_wp_change.cpp: main at 0x318b60, 8 bytes, linkage main__14classWP_CHANGEFv, return int.
//
// Retail code: jr ra; delay slot 24020001.
// The body is INFERRED from that delay slot, not recovered from
// source: the retail statement may have been an expression that
// constant-folded.
// Class data members are deliberately not declared, because this
// function touches none of them.

int classWP_CHANGE::main()
{
    return 1;
}

#endif
