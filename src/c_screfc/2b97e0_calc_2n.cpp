// Recovered from c_screfc.cpp: classSCREFC::calc_2n at 0x2b97e0,
// 320 bytes. The last threshold returns 12 below 4097 and 0 above;
// the model had the two return values inverted.

#ifndef RECOVERED_CALC_2N_CPP
#define RECOVERED_CALC_2N_CPP

class classSCREFC {
public:
    unsigned int calc_2n(int v);
};

unsigned int classSCREFC::calc_2n(int v)
{
    if (v < 2) return 0;
    if (v < 3) return 1;
    if (v < 5) return 2;
    if (v < 9) return 3;
    if (v < 17) return 4;
    if (v < 33) return 5;
    if (v < 65) return 6;
    if (v < 129) return 7;
    if (v < 257) return 8;
    if (v < 513) return 9;
    if (v < 1025) return 10;
    if (v < 2049) return 11;
    if (v < 4097) return 12;
    return 0;
}

#endif
