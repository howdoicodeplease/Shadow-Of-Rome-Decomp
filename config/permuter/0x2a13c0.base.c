
typedef
   struct bz_stream {
      char *next_in;
      unsigned int avail_in;
      unsigned int total_in_lo32;
      char *next_out;
      unsigned int avail_out;
      unsigned int total_out_lo32;
      void *state;
      void *(*bzalloc)(void *,int,int);
      void (*bzfree)(void *,void *);
      void *opaque;
   }
   bz_stream;
typedef struct BzipUnusedFile FILE;
extern int BZ2_bzCompressInit (
      bz_stream* strm,
      int blockSize100k,
      int verbosity,
      int workFactor
   );
extern int BZ2_bzCompress (
      bz_stream* strm,
      int action
   );
extern int BZ2_bzCompressEnd (
      bz_stream* strm
   );
extern int BZ2_bzDecompressInit (
      bz_stream *strm,
      int verbosity,
      int small
   );
extern int BZ2_bzDecompress (
      bz_stream* strm
   );
extern int BZ2_bzDecompressEnd (
      bz_stream *strm
   );
extern int BZ2_bzBuffToBuffCompress (
      char* dest,
      unsigned int* destLen,
      char* source,
      unsigned int sourceLen,
      int blockSize100k,
      int verbosity,
      int workFactor
   );
extern int BZ2_bzBuffToBuffDecompress (
      char* dest,
      unsigned int* destLen,
      char* source,
      unsigned int sourceLen,
      int small,
      int verbosity
   );
extern const char * BZ2_bzlibVersion (
      void
   );

typedef char Char;
typedef int Bool;
typedef unsigned char UChar;
typedef int Int32;
typedef unsigned int UInt32;
typedef short Int16;
typedef unsigned short UInt16;
extern void bz_internal_error ( int errcode );
extern Int32 BZ2_rNums[512];
extern UInt32 BZ2_crc32Table[256];
typedef
   struct {
      bz_stream* strm;
      Int32 mode;
      Int32 state;
      UInt32 avail_in_expect;
      UInt32* arr1;
      UInt32* arr2;
      UInt32* ftab;
      Int32 origPtr;
      UInt32* ptr;
      UChar* block;
      UInt16* mtfv;
      UChar* zbits;
      Int32 workFactor;
      UInt32 state_in_ch;
      Int32 state_in_len;
      Int32 rNToGo; Int32 rTPos;
      Int32 nblock;
      Int32 nblockMAX;
      Int32 numZ;
      Int32 state_out_pos;
      Int32 nInUse;
      Bool inUse[256];
      UChar unseqToSeq[256];
      UInt32 bsBuff;
      Int32 bsLive;
      UInt32 blockCRC;
      UInt32 combinedCRC;
      Int32 verbosity;
      Int32 blockNo;
      Int32 blockSize100k;
      Int32 nMTF;
      Int32 mtfFreq [258];
      UChar selector [(2 + (900000 / 50))];
      UChar selectorMtf[(2 + (900000 / 50))];
      UChar len [6][258];
      Int32 code [6][258];
      Int32 rfreq [6][258];
      UInt32 len_pack[258][4];
   }
   EState;
extern void
BZ2_blockSort ( EState* );
extern void
BZ2_compressBlock ( EState*, Bool );
extern void
BZ2_bsInitWrite ( EState* );
extern void
BZ2_hbAssignCodes ( Int32*, UChar*, Int32, Int32, Int32 );
extern void
BZ2_hbMakeCodeLengths ( UChar*, Int32*, Int32, Int32 );
typedef
   struct DState {
      bz_stream* strm;
      Int32 state;
      UChar state_out_ch;
      Int32 state_out_len;
      UInt32 blockRandomised;
      Int32 rNToGo;
      UInt32 bsBuff;
      Int32 bsLive;
      Int32 blockSize100k;
      UInt32 smallDecompress;
      Int32 currBlockNo;
      Int32 verbosity;
      Int32 origPtr;
      UInt32 tPos;
      Int32 k0;
      Int32 unzftab[256];
      Int32 nblock_used;
      Int32 cftab[257];
      Int32 cftabCopy[257];
      UInt32 *tt;
      UInt16 *ll16;
      UChar *ll4;
      UInt32 storedBlockCRC;
      UInt32 storedCombinedCRC;
      UInt32 calculatedBlockCRC;
      UInt32 calculatedCombinedCRC;
      Int32 nInUse;
      UInt32 inUse[256];
      UInt32 inUse16[16];
      UChar seqToUnseq[256];
      UChar mtfa [4096];
      Int32 mtfbase[256 / 16];
      UChar selector [(2 + (900000 / 50))];
      UChar selectorMtf[(2 + (900000 / 50))];
      UChar len [6][258];
      Int32 limit [6][258];
      Int32 base [6][258];
      Int32 perm [6][258];
      Int32 minLens[6];
      Int32 save_i;
      Int32 save_j;
      Int32 save_t;
      Int32 save_alphaSize;
      Int32 save_nGroups;
      Int32 save_nSelectors;
      Int32 save_EOB;
      Int32 save_groupNo;
      Int32 save_groupPos;
      Int32 save_nextSym;
      Int32 save_nblockMAX;
      Int32 save_nblock;
      Int32 save_es;
      Int32 save_N;
      Int32 save_curr;
      Int32 save_zt;
      Int32 save_zn;
      Int32 save_zvec;
      Int32 save_zj;
      Int32 save_gSel;
      Int32 save_gMinlen;
      Int32* save_gLimit;
      Int32* save_gBase;
      Int32* save_gPerm;
   }
   DState;
extern Int32
indexsintoF ( Int32, Int32* );
extern Int32
decompress ( DState* );
extern void
hbCreateDecodeTables ( Int32*, Int32*, Int32*, UChar*,
                           Int32, Int32, Int32 );
 int retail_random(void);
void makeMaps_d ( DState* s );
Int32 decompress ( DState* s )
{
   UChar uc;
   Int32 retVal;
   Int32 minLen, maxLen;
   bz_stream* strm = s->strm;
   Int32 i;
   Int32 j;
   Int32 t;
   Int32 alphaSize;
   Int32 EOB;
   Int32 groupNo;
   Int32 groupPos;
   Int32 nextSym;
   Int32 nblockMAX;
   Int32 nblock;
   Int32 es;
   Int32 N;
   Int32 zt;
   Int32 zn;
   Int32 zvec;
   Int32 gSel;
   Int32 gMinlen;
   Int32* gLimit;
   Int32* gBase;
   Int32* gPerm;
   Int32 nGroups;
   Int32 nSelectors;
   Int32 curr;
   Int32 zj;
   if (s->state == 10) {
      s->save_i = 0;
      s->save_j = 0;
      s->save_t = 0;
      s->save_alphaSize = 0;
      s->save_nGroups = 0;
      s->save_nSelectors = 0;
      s->save_EOB = 0;
      s->save_groupNo = 0;
      s->save_groupPos = 0;
      s->save_nextSym = 0;
      s->save_nblockMAX = 0;
      s->save_nblock = 0;
      s->save_es = 0;
      s->save_N = 0;
      s->save_curr = 0;
      s->save_zt = 0;
      s->save_zn = 0;
      s->save_zvec = 0;
      s->save_zj = 0;
      s->save_gSel = 0;
      s->save_gMinlen = 0;
      s->save_gLimit = 0;
      s->save_gBase = 0;
      s->save_gPerm = 0;
   }
   i = s->save_i;
   j = s->save_j;
   t = s->save_t;
   alphaSize = s->save_alphaSize;
   nGroups = s->save_nGroups;
   nSelectors = s->save_nSelectors;
   EOB = s->save_EOB;
   groupNo = s->save_groupNo;
   groupPos = s->save_groupPos;
   nextSym = s->save_nextSym;
   nblockMAX = s->save_nblockMAX;
   nblock = s->save_nblock;
   es = s->save_es;
   N = s->save_N;
   curr = s->save_curr;
   zt = s->save_zt;
   zn = s->save_zn;
   zvec = s->save_zvec;
   zj = s->save_zj;
   gSel = s->save_gSel;
   gMinlen = s->save_gMinlen;
   gLimit = s->save_gLimit;
   gBase = s->save_gBase;
   gPerm = s->save_gPerm;
   retVal = 0;
   retVal = 0;
   switch (s->state) {
      case 10: s->blockSize100k = 1;
      if (s->smallDecompress) {
         s->ll16 = (UInt16*)(strm->bzalloc)(strm->opaque,(s->blockSize100k * 100000 * sizeof(UInt16)),1);
         s->ll4 = (UChar*)(strm->bzalloc)(strm->opaque,(((1 + s->blockSize100k * 100000) >> 1) * sizeof(UChar)),1);
         if (s->ll16 == 0 || s->ll4 == 0) { retVal = (-3); goto save_state_and_return; };;
      } else {
         s->tt = (UInt32*)(strm->bzalloc)(strm->opaque,(s->blockSize100k * 100000 * sizeof(Int32)),1);
         if (s->tt == 0) { retVal = (-3); goto save_state_and_return; };;
      }
      case 14: s->state = 14; read_test_14: { Int32 available = s->bsLive; if (available < (8)) goto read_more_14; Int32 left = available - (8); UInt32 value = s->bsBuff >> left; s->bsLive = left; uc = value & ((1 << (8)) - 1); goto read_done_14; } read_more_14: if (s->strm->avail_in == 0) { retVal = 0; goto save_state_and_return; };; s->bsBuff = (s->bsBuff << 8) | (UInt32)(*((UChar*)s->strm->next_in)); s->bsLive += 8; s->strm->next_in++; s->strm->avail_in--; s->strm->total_in_lo32++; goto read_test_14; read_done_14: ;;
      if (uc == 0x17) goto stream_end;
      s->currBlockNo++;
      case 24: s->state = 24; read_test_24: { Int32 available = s->bsLive; if (available < (1)) goto read_more_24; Int32 left = available - (1); UInt32 value = s->bsBuff >> left; s->bsLive = left; s->blockRandomised = value & ((1 << (1)) - 1); goto read_done_24; } read_more_24: if (s->strm->avail_in == 0) { retVal = 0; goto save_state_and_return; };; s->bsBuff = (s->bsBuff << 8) | (UInt32)(*((UChar*)s->strm->next_in)); s->bsLive += 8; s->strm->next_in++; s->strm->avail_in--; s->strm->total_in_lo32++; goto read_test_24; read_done_24: ;;
      s->origPtr = 0;
      case 25: s->state = 25; read_test_25: { Int32 available = s->bsLive; if (available < (8)) goto read_more_25; Int32 left = available - (8); UInt32 value = s->bsBuff >> left; s->bsLive = left; uc = value & ((1 << (8)) - 1); goto read_done_25; } read_more_25: if (s->strm->avail_in == 0) { retVal = 0; goto save_state_and_return; };; s->bsBuff = (s->bsBuff << 8) | (UInt32)(*((UChar*)s->strm->next_in)); s->bsLive += 8; s->strm->next_in++; s->strm->avail_in--; s->strm->total_in_lo32++; goto read_test_25; read_done_25: ;;
      s->origPtr = (s->origPtr << 8) | ((Int32)uc);
      case 26: s->state = 26; read_test_26: { Int32 available = s->bsLive; if (available < (8)) goto read_more_26; Int32 left = available - (8); UInt32 value = s->bsBuff >> left; s->bsLive = left; uc = value & ((1 << (8)) - 1); goto read_done_26; } read_more_26: if (s->strm->avail_in == 0) { retVal = 0; goto save_state_and_return; };; s->bsBuff = (s->bsBuff << 8) | (UInt32)(*((UChar*)s->strm->next_in)); s->bsLive += 8; s->strm->next_in++; s->strm->avail_in--; s->strm->total_in_lo32++; goto read_test_26; read_done_26: ;;
      s->origPtr = (s->origPtr << 8) | ((Int32)uc);
      case 27: s->state = 27; read_test_27: { Int32 available = s->bsLive; if (available < (8)) goto read_more_27; Int32 left = available - (8); UInt32 value = s->bsBuff >> left; s->bsLive = left; uc = value & ((1 << (8)) - 1); goto read_done_27; } read_more_27: if (s->strm->avail_in == 0) { retVal = 0; goto save_state_and_return; };; s->bsBuff = (s->bsBuff << 8) | (UInt32)(*((UChar*)s->strm->next_in)); s->bsLive += 8; s->strm->next_in++; s->strm->avail_in--; s->strm->total_in_lo32++; goto read_test_27; read_done_27: ;;
      s->origPtr = (s->origPtr << 8) | ((Int32)uc);
      for (i = 0; i < 16; i++) {
         case 28: s->state = 28; read_test_28: { Int32 available = s->bsLive; if (available < (1)) goto read_more_28; Int32 left = available - (1); UInt32 value = s->bsBuff >> left; s->bsLive = left; uc = value & ((1 << (1)) - 1); goto read_done_28; } read_more_28: if (s->strm->avail_in == 0) { retVal = 0; goto save_state_and_return; };; s->bsBuff = (s->bsBuff << 8) | (UInt32)(*((UChar*)s->strm->next_in)); s->bsLive += 8; s->strm->next_in++; s->strm->avail_in--; s->strm->total_in_lo32++; goto read_test_28; read_done_28: ;;
         if (uc == 1)
            *((Bool*)(((UInt32)i << 2) + (UInt32)s->inUse16)) = ((Bool)1); else
            { UInt32 base = (UInt32)s->inUse16; UInt32 scaled = ((UInt32)i << 2); PERM_IGNORE(asm("" : : "r"(scaled));) Bool* slot = (Bool*)(base + scaled); *slot = ((Bool)0); }
      }
      for (i = 0; i < 256; i++) s->inUse[i] = ((Bool)0);
      for (i = 0; i < 16; i++) {
         UInt32 base = (UInt32)s->inUse16; UInt32 scaled = ((UInt32)i << 2); PERM_IGNORE(asm("" : : "r"(scaled));)
         if (*(Bool*)(base + scaled))
            for (j = 0; j < 16; j++) {
               case 29: s->state = 29; read_test_29: { Int32 available = s->bsLive; if (available < (1)) goto read_more_29; Int32 left = available - (1); UInt32 value = s->bsBuff >> left; s->bsLive = left; uc = value & ((1 << (1)) - 1); goto read_done_29; } read_more_29: if (s->strm->avail_in == 0) { retVal = 0; goto save_state_and_return; };; s->bsBuff = (s->bsBuff << 8) | (UInt32)(*((UChar*)s->strm->next_in)); s->bsLive += 8; s->strm->next_in++; s->strm->avail_in--; s->strm->total_in_lo32++; goto read_test_29; read_done_29: ;;
               if (uc == 1) *((Bool*)((UInt32)s->inUse + (UInt32)(i * 16 + j) * sizeof(Bool))) = ((Bool)1);
            }
      }
      makeMaps_d ( s );
      alphaSize = s->nInUse+2;
      case 30: s->state = 30; read_test_30: { Int32 available = s->bsLive; if (available < (3)) goto read_more_30; Int32 left = available - (3); UInt32 value = s->bsBuff >> left; s->bsLive = left; nGroups = value & ((1 << (3)) - 1); goto read_done_30; } read_more_30: if (s->strm->avail_in == 0) { retVal = 0; goto save_state_and_return; };; s->bsBuff = (s->bsBuff << 8) | (UInt32)(*((UChar*)s->strm->next_in)); s->bsLive += 8; s->strm->next_in++; s->strm->avail_in--; s->strm->total_in_lo32++; goto read_test_30; read_done_30: ;;
      case 31: s->state = 31; read_test_31: { Int32 available = s->bsLive; if (available < (15)) goto read_more_31; Int32 left = available - (15); UInt32 value = s->bsBuff >> left; s->bsLive = left; nSelectors = value & ((1 << (15)) - 1); goto read_done_31; } read_more_31: if (s->strm->avail_in == 0) { retVal = 0; goto save_state_and_return; };; s->bsBuff = (s->bsBuff << 8) | (UInt32)(*((UChar*)s->strm->next_in)); s->bsLive += 8; s->strm->next_in++; s->strm->avail_in--; s->strm->total_in_lo32++; goto read_test_31; read_done_31: ;;
      for (i = 0; i < nSelectors; i++) {
         j = 0;
         while (((Bool)1)) {
            case 32: s->state = 32; read_test_32: { Int32 available = s->bsLive; if (available < (1)) goto read_more_32; Int32 left = available - (1); UInt32 value = s->bsBuff >> left; s->bsLive = left; uc = value & ((1 << (1)) - 1); goto read_done_32; } read_more_32: if (s->strm->avail_in == 0) { retVal = 0; goto save_state_and_return; };; s->bsBuff = (s->bsBuff << 8) | (UInt32)(*((UChar*)s->strm->next_in)); s->bsLive += 8; s->strm->next_in++; s->strm->avail_in--; s->strm->total_in_lo32++; goto read_test_32; read_done_32: ;;
            if (uc == 0) break;
            j++;
            if (j > 5) { retVal = (-4); goto save_state_and_return; };;
         }
         *(UChar*)((UInt32)s->selectorMtf + (UInt32)i) = j;
      }
      {
         UChar storage[6], v;
         for (v = 0; v < nGroups; v++) { UChar* const pos = storage; const UChar idx = v; pos[(UChar)idx] = v; }
         for (i = 0; i < nSelectors; ++i) {
             UChar* decodePos = storage; UInt32 row = (UInt32)s + (UInt32)i;
            v = s->selectorMtf[i];
            UChar tmp = *(UChar*)((UInt32)decodePos + v);
            while (v > 0) { decodePos[v] = decodePos[v-1]; --v; }
            storage[0] = tmp;
            s->selector[i] = tmp;
         }
      }
      for (t = 0; t < nGroups; t++) {
         case 33: s->state = 33; read_test_33: { Int32 available = s->bsLive; if (available < (5)) goto read_more_33; Int32 left = available - (5); UInt32 value = s->bsBuff >> left; s->bsLive = left; curr = value & ((1 << (5)) - 1); goto read_done_33; } read_more_33: if (s->strm->avail_in == 0) { retVal = 0; goto save_state_and_return; };; s->bsBuff = (s->bsBuff << 8) | (UInt32)(*((UChar*)s->strm->next_in)); s->bsLive += 8; s->strm->next_in++; s->strm->avail_in--; s->strm->total_in_lo32++; goto read_test_33; read_done_33: ;;
         for (i = 0; i < alphaSize;) {
            UInt32 rowPart;
            while (((Bool)1)) {
               if (curr < 1 || curr > 20) { retVal = (-4); goto save_state_and_return; };;
               case 34: s->state = 34; read_test_34: { Int32 available = s->bsLive; if (available < (1)) goto read_more_34; Int32 left = available - (1); UInt32 value = s->bsBuff >> left; s->bsLive = left; uc = value & ((1 << (1)) - 1); goto read_done_34; } read_more_34: if (s->strm->avail_in == 0) { retVal = 0; goto save_state_and_return; };; s->bsBuff = (s->bsBuff << 8) | (UInt32)(*((UChar*)s->strm->next_in)); s->bsLive += 8; s->strm->next_in++; s->strm->avail_in--; s->strm->total_in_lo32++; goto read_test_34; read_done_34: ;;
               rowPart = (UInt32)t << 7; if (uc == 0) break;
               case 35: s->state = 35; read_test_35: { Int32 available = s->bsLive; if (available < (1)) goto read_more_35; Int32 left = available - (1); UInt32 value = s->bsBuff >> left; s->bsLive = left; uc = value & ((1 << (1)) - 1); goto read_done_35; } read_more_35: if (s->strm->avail_in == 0) { retVal = 0; goto save_state_and_return; };; s->bsBuff = (s->bsBuff << 8) | (UInt32)(*((UChar*)s->strm->next_in)); s->bsLive += 8; s->strm->next_in++; s->strm->avail_in--; s->strm->total_in_lo32++; goto read_test_35; read_done_35: ;;
               if (uc == 0) curr++; else curr--;
            }
            const Int32 stride = ((UInt32)(t * 129)) * 2; UChar* row = (UChar*)((UInt32)s->len + stride); PERM_IGNORE(asm("addiu %0,%0,0" : : "r"(row));) UChar* slot = row + i; i++; *slot = curr;
         }
      }
      for (t = 0; t < nGroups; t++) {
         minLen = 32;
         maxLen = 0;
         for (i = 0; i < alphaSize; i++) {
            if (s->len[t][i] > maxLen) maxLen = s->len[t][i];
            if (s->len[t][i] < minLen) minLen = s->len[t][i];
         }
         hbCreateDecodeTables (
            &(s->limit[t][0]),
            &(s->base[t][0]),
            &(s->perm[t][0]),
            &(s->len[t][0]),
            minLen, maxLen, alphaSize
         );
         s->minLens[t] = minLen;
      }
      EOB = s->nInUse+1;
      nblockMAX = 100000 * s->blockSize100k;
      groupNo = -1;
      groupPos = 0;
      for (i = 0; i <= 255; i++) s->unzftab[i] = 0;
      {
         Int32 ii, jj, kk;
         kk = 4096 -1;
         for (ii = 256 / 16 - 1; ii >= 0; ii--) {
            for (jj = 16 -1; jj >= 0; jj--) {
               s->mtfa[kk] = (UChar)(ii * 16 + jj);
               kk--;
            }
            s->mtfbase[ii] = kk + 1;
         }
      }
      nblock = 0;
      { if (groupPos == 0) { groupNo++; groupPos = 50; gSel = *((UChar*)((UInt32)s->selector + (UInt32)groupNo)); UInt32 base = (UInt32)s->minLens; UInt32 scaled = ((UInt32)gSel << 2); PERM_IGNORE(asm("" : : "r"(scaled));) Int32* slot = (Int32*)(base + scaled); gMinlen = *slot; gLimit = &(s->limit[gSel][0]); gPerm = &(s->perm[gSel][0]); gBase = &(s->base[gSel][0]); } groupPos--; zn = gMinlen; case 36: s->state = 36; read_test_36: { Int32 available = s->bsLive; if (available < (zn)) goto read_more_36; UInt32 v; v = (s->bsBuff >> (s->bsLive - (zn))) & ((1 << (zn)) - 1); s->bsLive -= (zn); zvec = v; goto read_done_36; } read_more_36: if (s->strm->avail_in == 0) { retVal = 0; goto save_state_and_return; };; s->bsBuff = (s->bsBuff << 8) | (UInt32)(*((UChar*)s->strm->next_in)); s->bsLive += 8; s->strm->next_in++; s->strm->avail_in--; s->strm->total_in_lo32++; goto read_test_36; read_done_36: ;; while (zvec > gLimit[zn]) { zn++; case 37: s->state = 37; read_test_37: { Int32 available = s->bsLive; if (available < (1)) goto read_more_37; Int32 left = available - (1); UInt32 value = s->bsBuff >> left; s->bsLive = left; zj = value & ((1 << (1)) - 1); goto read_done_37; } read_more_37: if (s->strm->avail_in == 0) { retVal = 0; goto save_state_and_return; };; s->bsBuff = (s->bsBuff << 8) | (UInt32)(*((UChar*)s->strm->next_in)); s->bsLive += 8; s->strm->next_in++; s->strm->avail_in--; s->strm->total_in_lo32++; goto read_test_37; read_done_37: ;; zvec = (zvec << 1) | zj; }; nextSym = gPerm[zvec - gBase[zn]]; };
      while (((Bool)1)) {
         if (nextSym == EOB) break;
         if (nextSym == 0 || nextSym == 1) {
            es = -1;
            N = 1;
            do {
               if (nextSym == 0) es = es + (0+1) * N; else
               if (nextSym == 1) es = es + (1+1) * N;
               N = N * 2;
               { if (groupPos == 0) { groupNo++; groupPos = 50; gSel = *((UChar*)((UInt32)s->selector + (UInt32)groupNo)); UInt32 base = (UInt32)s->minLens; UInt32 scaled = ((UInt32)gSel << 2); PERM_IGNORE(asm("" : : "r"(scaled));) Int32* slot = (Int32*)(base + scaled); gMinlen = *slot; gLimit = &(s->limit[gSel][0]); gPerm = &(s->perm[gSel][0]); gBase = &(s->base[gSel][0]); } groupPos--; zn = gMinlen; case 38: s->state = 38; read_test_38: { Int32 available = s->bsLive; if (available < (zn)) goto read_more_38; UInt32 v; v = (s->bsBuff >> (s->bsLive - (zn))) & ((1 << (zn)) - 1); s->bsLive -= (zn); zvec = v; goto read_done_38; } read_more_38: if (s->strm->avail_in == 0) { retVal = 0; goto save_state_and_return; };; s->bsBuff = (s->bsBuff << 8) | (UInt32)(*((UChar*)s->strm->next_in)); s->bsLive += 8; s->strm->next_in++; s->strm->avail_in--; s->strm->total_in_lo32++; goto read_test_38; read_done_38: ;; while (zvec > gLimit[zn]) { zn++; case 39: s->state = 39; read_test_39: { Int32 available = s->bsLive; if (available < (1)) goto read_more_39; Int32 left = available - (1); UInt32 value = s->bsBuff >> left; s->bsLive = left; zj = value & ((1 << (1)) - 1); goto read_done_39; } read_more_39: if (s->strm->avail_in == 0) { retVal = 0; goto save_state_and_return; };; s->bsBuff = (s->bsBuff << 8) | (UInt32)(*((UChar*)s->strm->next_in)); s->bsLive += 8; s->strm->next_in++; s->strm->avail_in--; s->strm->total_in_lo32++; goto read_test_39; read_done_39: ;; zvec = (zvec << 1) | zj; }; nextSym = gPerm[zvec - gBase[zn]]; };
            }
               while (nextSym == 0 || nextSym == 1);
            es++;
            uc = *((UChar*)((UInt32)s->seqToUnseq + *(UChar*)((UInt32)s->mtfa + (UInt32)*(Int32*)((UInt32)s->mtfbase))));
            UInt32 base = (UInt32)s->unzftab; UInt32 scaled = ((UInt32)uc << 2); PERM_IGNORE(asm("" : : "r"(scaled));) Int32* slot = (Int32*)(base + scaled); *slot += es;
            if (s->smallDecompress)
               while (es > 0) {
                  s->ll16[nblock] = (UInt16)uc;
                  nblock++;
                  es--;
               }
            else
               while (es > 0) {
                  s->tt[nblock] = (UInt32)uc;
                  nblock++;
                  es--;
               };
            if (nblock > nblockMAX) { retVal = (-4); goto save_state_and_return; };;
            continue;
         } else {
            if (nblock > nblockMAX) { retVal = (-4); goto save_state_and_return; };;
            {
               Int32 ii, jj, kk, pp, lno, off;
               UInt32 nn;
               nn = (UInt32)(nextSym - 1);
               if (nn < 16) {
                  pp = *(Int32*)((UInt32)s->mtfbase);
                  UInt32 offset = (UInt32)s->mtfa + (UInt32)pp;
                  int first = nn < 4;
                  PERM_IGNORE(asm("" : : "r"(first));)
                  PERM_IGNORE(asm("addiu %0,%0,0" : : "r"(offset));)
                  uc = *(UChar*)(offset + nn);
                  if (!first) do { Int32 z = pp+nn; s->mtfa[(z) ] = s->mtfa[(z)-1]; s->mtfa[(z)-1] = s->mtfa[(z)-2]; s->mtfa[(z)-2] = s->mtfa[(z)-3]; s->mtfa[(z)-3] = s->mtfa[(z)-4]; nn -= 4; } while (nn > 3);
                  while (nn > 0) {
                     s->mtfa[(pp+nn)] = s->mtfa[(pp+nn)-1]; nn--;
                  };
                  UInt32 base = (UInt32)s + ((UInt32)&((DState*)0)->mtfa); *(UChar*)(base + (UInt32)pp) = uc;
               } else {
                  lno = nn / 16;
                  UInt32 stride = (UInt32)lno * 4;
                  off = nn % 16;
                  Int32 first = (*(Int32*)((UInt32)s->mtfbase + stride));
                  pp = first + off;
                  UInt32 bytes = (UInt32)s + ((UInt32)&((DState*)0)->mtfa); uc = *(UChar*)(bytes + (UInt32)pp);
                  while (pp > *(Int32*)((UInt32)s + stride + ((UInt32)&((DState*)0)->mtfbase))) { *(UChar*)((UInt32)s + (UInt32)pp + ((UInt32)&((DState*)0)->mtfa)) = *(UChar*)((UInt32)s + (UInt32)pp + (((UInt32)&((DState*)0)->mtfa) - 1)); --pp; }
                  ++(*(Int32*)((UInt32)s->mtfbase + stride));
                  while (lno > 0) {
                     UInt32 row = (UInt32)s + stride;
                     --lno; stride -= 4;
                     --*(Int32*)(row + ((UInt32)&((DState*)0)->mtfbase));
                     Int32 tail = *(Int32*)(row + (((UInt32)&((DState*)0)->mtfbase) - sizeof(Int32)));
                     Int32 dest = *(Int32*)(row + ((UInt32)&((DState*)0)->mtfbase));
                     *(UChar*)((UInt32)s + (UInt32)dest + ((UInt32)&((DState*)0)->mtfa)) = *(UChar*)((UInt32)s + (UInt32)tail + (((UInt32)&((DState*)0)->mtfa) + 15));
                  }
                  --s->mtfbase[0];
                  UInt32 base = (UInt32)s->mtfa; UInt32 scaled = (UInt32)(s->mtfbase[0]); PERM_IGNORE(asm("" : : "r"(scaled));) UChar* slot = (UChar*)(base + scaled); *slot = uc;
                  if (s->mtfbase[0] == 0) {
                     kk = 4096 -1;
                     ii = 15; UInt32 rowOffset = 60;
                     for (; ii >= 0; --ii) {
                        jj = 15;
                        for (; jj >= 0; --jj) {
                           UInt32 row = (UInt32)s + rowOffset; Int32 head = *(Int32*)(row + ((UInt32)&((DState*)0)->mtfbase));
                           *(UChar*)((UInt32)s + (UInt32)kk + ((UInt32)&((DState*)0)->mtfa)) = *(UChar*)((UInt32)((UChar*)((UInt32)s + (UInt32)head) + jj) + ((UInt32)&((DState*)0)->mtfa));
                           --kk;
                        }
                        UInt32 row = (UInt32)s + rowOffset; *(Int32*)(row + ((UInt32)&((DState*)0)->mtfbase)) = kk + 1;
                        rowOffset -= 4;
                     }
                  }
               }
            }
            (*(Int32*)((UInt32)s->unzftab + ((UInt32)(*((UChar*)((UInt32)s + ((UInt32)&((DState*)0)->seqToUnseq) + (UInt32)uc))) << 2)))++;
            if (s->smallDecompress)
               s->ll16[nblock] = (UInt16)(*((UChar*)((UInt32)s->seqToUnseq + (UInt32)uc))); else
               s->tt[nblock] = (UInt32)(*((UChar*)((UInt32)s->seqToUnseq + (UInt32)uc)));
            nblock++;
            { if (groupPos == 0) { groupNo++; groupPos = 50; gSel = *((UChar*)((UInt32)s->selector + (UInt32)groupNo)); UInt32 base = (UInt32)s->minLens; UInt32 scaled = ((UInt32)gSel << 2); PERM_IGNORE(asm("" : : "r"(scaled));) Int32* slot = (Int32*)(base + scaled); gMinlen = *slot; gLimit = &(s->limit[gSel][0]); gPerm = &(s->perm[gSel][0]); gBase = &(s->base[gSel][0]); } groupPos--; zn = gMinlen; case 40: s->state = 40; read_test_40: { Int32 available = s->bsLive; if (available < (zn)) goto read_more_40; UInt32 v; v = (s->bsBuff >> (s->bsLive - (zn))) & ((1 << (zn)) - 1); s->bsLive -= (zn); zvec = v; goto read_done_40; } read_more_40: if (s->strm->avail_in == 0) { retVal = 0; goto save_state_and_return; };; s->bsBuff = (s->bsBuff << 8) | (UInt32)(*((UChar*)s->strm->next_in)); s->bsLive += 8; s->strm->next_in++; s->strm->avail_in--; s->strm->total_in_lo32++; goto read_test_40; read_done_40: ;; while (zvec > gLimit[zn]) { zn++; case 41: s->state = 41; read_test_41: { Int32 available = s->bsLive; if (available < (1)) goto read_more_41; Int32 left = available - (1); UInt32 value = s->bsBuff >> left; s->bsLive = left; zj = value & ((1 << (1)) - 1); goto read_done_41; } read_more_41: if (s->strm->avail_in == 0) { retVal = 0; goto save_state_and_return; };; s->bsBuff = (s->bsBuff << 8) | (UInt32)(*((UChar*)s->strm->next_in)); s->bsLive += 8; s->strm->next_in++; s->strm->avail_in--; s->strm->total_in_lo32++; goto read_test_41; read_done_41: ;; zvec = (zvec << 1) | zj; }; nextSym = gPerm[zvec - gBase[zn]]; };
            continue;
         }
      }
      s->state_out_len = 0;
      s->state_out_ch = 0;
      { s->calculatedBlockCRC = 0xffffffffL; };
      s->state = 2;
      if (s->verbosity >= 2) ;
      s->cftab[0] = 0;
      for (i = 1; i <= 256; i++) s->cftab[i] = s->unzftab[i-1];
      for (i = 1; i <= 256; i++) s->cftab[i] += s->cftab[i-1];
      if (s->smallDecompress) {
         for (i = 0; i <= 256; i++) s->cftabCopy[i] = s->cftab[i];
         for (i = 0; i < nblock; i++) {
            uc = (UChar)(s->ll16[i]);
            { s->ll16[i] = (UInt16)(s->cftabCopy[uc] & 0x0000ffff); { if (((i) & 0x1) == 0) s->ll4[(i) >> 1] = (s->ll4[(i) >> 1] & 0xf0) | (s->cftabCopy[uc] >> 16); else s->ll4[(i) >> 1] = (s->ll4[(i) >> 1] & 0x0f) | ((s->cftabCopy[uc] >> 16) << 4); }; };
            s->cftabCopy[uc]++;
         }
         i = s->origPtr;
         j = (((UInt32)s->ll16[i]) | (((((UInt32)(s->ll4[(i) >> 1])) >> (((i) << 2) & 0x4)) & 0xF) << 16));
         do {
            Int32 tmp = (((UInt32)s->ll16[j]) | (((((UInt32)(s->ll4[(j) >> 1])) >> (((j) << 2) & 0x4)) & 0xF) << 16));
            { s->ll16[j] = (UInt16)(i & 0x0000ffff); { if (((j) & 0x1) == 0) s->ll4[(j) >> 1] = (s->ll4[(j) >> 1] & 0xf0) | (i >> 16); else s->ll4[(j) >> 1] = (s->ll4[(j) >> 1] & 0x0f) | ((i >> 16) << 4); }; };
            i = j;
            j = tmp;
         }
            while (i != s->origPtr);
         s->tPos = s->origPtr;
         s->nblock_used = 0;
         if (s->blockRandomised) {
            s->rNToGo = 0;
            s->k0 = indexsintoF ( s->tPos, s->cftab ); s->tPos = (((UInt32)s->ll16[s->tPos]) | (((((UInt32)(s->ll4[(s->tPos) >> 1])) >> (((s->tPos) << 2) & 0x4)) & 0xF) << 16));; s->nblock_used++;
            if (s->rNToGo == 0) s->rNToGo = retail_random() % 904 + 48; --s->rNToGo; s->k0 ^= ((s->rNToGo == 1) ? 1 : 0);
         } else {
            s->k0 = indexsintoF ( s->tPos, s->cftab ); s->tPos = (((UInt32)s->ll16[s->tPos]) | (((((UInt32)(s->ll4[(s->tPos) >> 1])) >> (((s->tPos) << 2) & 0x4)) & 0xF) << 16));; s->nblock_used++;
         }
      } else {
         for (i = 0; i < nblock; i++) {
            uc = (UChar)(s->tt[i] & 0xff);
            s->tt[s->cftab[uc]] |= (i << 8);
            s->cftab[uc]++;
         }
         s->tPos = s->tt[s->origPtr] >> 8;
         s->nblock_used = 0;
         if (s->blockRandomised) {
            s->rNToGo = 0;
            s->tPos = s->tt[s->tPos]; s->k0 = (UChar)(s->tPos & 0xff); s->tPos >>= 8;; s->nblock_used++;
            if (s->rNToGo == 0) s->rNToGo = retail_random() % 904 + 48; --s->rNToGo; s->k0 ^= ((s->rNToGo == 1) ? 1 : 0);
         } else {
            s->tPos = s->tt[s->tPos]; s->k0 = (UChar)(s->tPos & 0xff); s->tPos >>= 8;; s->nblock_used++;
         }
      }
      { retVal = 0; goto save_state_and_return; };;
      default: break;
   }
   goto save_state_and_return;
stream_end:
   s->state = 1;
   retVal = 4;
   save_state_and_return:
   s->save_i = i;
   s->save_j = j;
   s->save_t = t;
   s->save_alphaSize = alphaSize;
   s->save_nGroups = nGroups;
   s->save_nSelectors = nSelectors;
   s->save_EOB = EOB;
   s->save_groupNo = groupNo;
   s->save_groupPos = groupPos;
   s->save_nextSym = nextSym;
   s->save_nblockMAX = nblockMAX;
   s->save_nblock = nblock;
   s->save_es = es;
   s->save_N = N;
   s->save_curr = curr;
   s->save_zt = zt;
   s->save_zn = zn;
   s->save_zvec = zvec;
   s->save_zj = zj;
   s->save_gSel = gSel;
   s->save_gMinlen = gMinlen;
   s->save_gLimit = gLimit;
   s->save_gBase = gBase;
   s->save_gPerm = gPerm;
   return retVal;
}
