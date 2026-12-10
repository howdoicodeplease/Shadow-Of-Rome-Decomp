// Dvd_load_sub_end_check  0x281bc0  (100 bytes)  from cms_ee.c
// Dvd_load_sub_end_check.  Decides whether a BGM stream load has finished: a
// null handle means "still busy", a negative status byte at handle+2 means
// error, and status 3 means done.  Only a finished stream closes the handle,
// clears the short at +0xa and reports 1.
//
// The three-way status value must feed a single `ret` local initialised to 0;
// returning 0 from each arm instead makes MWCC duplicate the exit block.

class CMS_BGM_STREAM {
public:
    char pad0[4];
    void *m4;
    char pad8[2];
    short ma;
};

extern "C" int Cms_CloseLoadHandle__FP14CMS_BGM_STREAM(CMS_BGM_STREAM *);

int Dvd_load_sub_end_check(CMS_BGM_STREAM *p)
{
    int v;
    int ret = 0;
    if (p->m4 == 0) {
        v = 1;
    }
    else {
        signed char c = *(signed char *)((char *)p->m4 + 2);
        if (c < 0) {
            v = -1;
        }
        else {
            v = (c ^ 3) != 0;
        }
    }
    if (v == 0) {
        *(short *)((char *)p + 0xa) = 0;
        Cms_CloseLoadHandle__FP14CMS_BGM_STREAM(p);
        ret = 1;
    }
    return ret;
}
