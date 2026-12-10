// bzip2 stream decompression dispatcher at 0x2a11a0.
class bz_stream;
struct DState {
    bz_stream* strm;
    int state;
    char beforeOut[4];
    int state_out_len;
    char beforeSmall[0x24-0x10];
    int smallDecompress;
    char beforeUsed[0x43c-0x28];
    int nblock_used;
    char beforeSaved[0xfd6c-0x440];
    int save_nblock;
};
class bz_stream {
public:
    char beforeState[0x18];
    void* state;
};
void unRLE_obuf_to_output_FAST(DState*);
void unRLE_obuf_to_output_SMALL(DState*);
int decompress(DState*);

int bzDecompress(bz_stream* strm)
{
    if (strm == 0) return -2;
    DState* s = (DState*)strm->state;
    if (s == 0) return -2;
    if (s->strm != strm) return -2;
    while (true) {
        if (s->state == 1) return -1;
        if (s->state == 2) {
            if (s->smallDecompress)
                unRLE_obuf_to_output_SMALL(s);
            else
                unRLE_obuf_to_output_FAST(s);
            if (s->nblock_used == s->save_nblock + 1 && s->state_out_len == 0)
                s->state = 14;
            else
                return 0;
        }
        if (s->state >= 10) {
            int result = decompress(s);
            if (result == 4) return result;
            if (s->state != 2) return result;
        }
    }
}
