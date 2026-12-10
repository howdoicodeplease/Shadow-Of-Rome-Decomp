#ifndef RECOVERED_C_PAD_CUSTOM_READ_CPP
#define RECOVERED_C_PAD_CUSTOM_READ_CPP

// Recovered from c_pad.cpp: classPAD::custom_read at 0x12d270, 172 bytes.
// Remaps the raw pad bits through the per-registration table:
//
//   pCustom->Old = pCustom->On;
//   for (i = 0; i < pCustom_info->Regist_num; i++) {
//       input  = pCustom_info->Input[i];
//       output = pCustom_info->Output[i];
//       if (in_on  & input) out_on  |= output;
//       if (in_trg & input) out_trg |= output;
//       if (in_rep & input) out_rep |= output;
//       if (in_chg & input) out_chg |= output;
//   }
//   pCustom->On/Trg/Rep/Chg = out_*;
//
// The Input load must precede the Output load (retail's a1 then a2 in the
// branch delay), and the four in_* masks are hoisted into registers before
// the loop.  PAD_WORK lays out Data at 0xc0, Custom at 0xe4 and Custom_info
// at 0xf8; PAD_CUSTOM_INFO is Output[32] at 0, Input[32] at 0x80 and
// Regist_num at 0x100.

class PAD_REPEAT {
public:
    unsigned char Start;
    unsigned char Next;
    unsigned char Start_old;
    unsigned char Next_old;
    unsigned char Timer[24];
};

class PAD_DATA {
public:
    unsigned int On;
    unsigned int Old;
    unsigned int Trg;
    unsigned int Chg;
    unsigned int Rep;
    unsigned char Rx, Ry, Lx, Ly, Lr, Ll, Lu, Ld;
    unsigned char Ru, Rr, Rd, Rl, L1, R1, L2, R2;
};

class PAD_CUSTOM {
public:
    unsigned int On;
    unsigned int Old;
    unsigned int Trg;
    unsigned int Rep;
    unsigned int Chg;
};

class PAD_CUSTOM_INFO {
public:
    unsigned int Output[32];
    unsigned int Input[32];
    int Regist_num;
};

class PAD_WORK {
public:
    unsigned char Info[0x1c];
    PAD_REPEAT Repeat;
    unsigned char Vib[0xc0 - 0x38];
    PAD_DATA Data;
    PAD_CUSTOM Custom;
    PAD_CUSTOM_INFO Custom_info;
};

class classPAD {
public:
    void custom_read(PAD_WORK *pPad_work);
};

void classPAD::custom_read(PAD_WORK *pPad_work)
{
    PAD_CUSTOM *pCustom = &pPad_work->Custom;
    PAD_DATA *pData = &pPad_work->Data;
    PAD_CUSTOM_INFO *pCustom_info = &pPad_work->Custom_info;
    int max = pCustom_info->Regist_num;
    unsigned int in_on = pData->On;
    unsigned int in_trg = pData->Trg;
    unsigned int in_rep = pData->Rep;
    unsigned int in_chg = pData->Chg;
    unsigned int out_on = 0;
    unsigned int out_trg = 0;
    unsigned int out_rep = 0;
    unsigned int out_chg = 0;
    unsigned int output;
    unsigned int input;
    int i;
    pCustom->Old = pCustom->On;
    for (i = 0; i < max; i++) {
        input = pCustom_info->Input[i];
        output = pCustom_info->Output[i];
        if (in_on & input)
            out_on |= output;
        if (in_trg & input)
            out_trg |= output;
        if (in_rep & input)
            out_rep |= output;
        if (in_chg & input)
            out_chg |= output;
    }
    pCustom->On = out_on;
    pCustom->Trg = out_trg;
    pCustom->Rep = out_rep;
    pCustom->Chg = out_chg;
}

#endif
