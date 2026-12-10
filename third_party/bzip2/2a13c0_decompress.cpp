// Modified bzip2 1.0.2 for the retail CPK stream layout.
#define BZ_NO_STDIO
#define BZ2_decompress decompress
#define BZ2_hbCreateDecodeTables hbCreateDecodeTables
#define BZ2_indexIntoF indexsintoF

/*-------------------------------------------------------------*/
/*--- Decompression machinery                               ---*/
/*---                                          decompress.c ---*/
/*-------------------------------------------------------------*/

/*--
  This file is a part of bzip2 and/or libbzip2, a program and
  library for lossless, block-sorting data compression.

  Copyright (C) 1996-2002 Julian R Seward.  All rights reserved.

  Redistribution and use in source and binary forms, with or without
  modification, are permitted provided that the following conditions
  are met:

  1. Redistributions of source code must retain the above copyright
     notice, this list of conditions and the following disclaimer.

  2. The origin of this software must not be misrepresented; you must 
     not claim that you wrote the original software.  If you use this 
     software in a product, an acknowledgment in the product 
     documentation would be appreciated but is not required.

  3. Altered source versions must be plainly marked as such, and must
     not be misrepresented as being the original software.

  4. The name of the author may not be used to endorse or promote 
     products derived from this software without specific prior written 
     permission.

  THIS SOFTWARE IS PROVIDED BY THE AUTHOR ``AS IS'' AND ANY EXPRESS
  OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
  WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
  ARE DISCLAIMED.  IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY
  DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
  DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE
  GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
  INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
  WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING
  NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
  SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.

  Julian Seward, Cambridge, UK.
  jseward@acm.org
  bzip2/libbzip2 version 1.0 of 21 March 2000

  This program is based on (at least) the work of:
     Mike Burrows
     David Wheeler
     Peter Fenwick
     Alistair Moffat
     Radford Neal
     Ian H. Witten
     Robert Sedgewick
     Jon L. Bentley

  For more information on these sources, see the manual.
--*/


#include "bzlib_private.h"
extern "C" int retail_random(void);
#undef BZ_RAND_INIT_MASK
#define BZ_RAND_INIT_MASK s->rNToGo = 0
#undef BZ_RAND_UPD_MASK
#define BZ_RAND_UPD_MASK if (s->rNToGo == 0) s->rNToGo = retail_random() % 904 + 48; --s->rNToGo


/*---------------------------------------------------*/
void makeMaps_d ( DState* s );



/*---------------------------------------------------*/
#define RETURN(rrr)                               \
   { retVal = rrr; goto save_state_and_return; };

#define GET_BITS_000(lll,vvv,nnn) \
case lll: \
s->state = lll; \
{ \
if (s->bsLive < (nnn)) { \
do { \
      if (s->strm->avail_in == 0) RETURN(BZ_OK); \
      s->bsBuff \
         = (s->bsBuff << 8) | \
           ((UInt32) \
              (*((UChar*)(s->strm->next_in)))); \
      s->bsLive += 8; \
      s->strm->next_in++; \
      s->strm->avail_in--; \
      s->strm->total_in_lo32++; \
} while (s->bsLive < (nnn)); \
} \
UInt32 v = (s->bsBuff >> (s->bsLive - (nnn))) & ((1 << (nnn)) - 1); \
s->bsLive -= (nnn); \
vvv = v; \
}

#define GET_UCHAR_000(lll,uuu)                        \
   GET_BITS_000(lll,uuu,8)

#define GET_BIT_000(lll,uuu)                          \
   GET_BITS_000(lll,uuu,1)

#define GET_BITS_001(lll,vvv,nnn) \
case lll: \
s->state = lll; \
{ \
while (s->bsLive < (nnn)) { \
      if (s->strm->avail_in == 0) RETURN(BZ_OK); \
      s->bsBuff \
         = (s->bsBuff << 8) | \
           ((UInt32) \
              (*((UChar*)(s->strm->next_in)))); \
      s->bsLive += 8; \
      s->strm->next_in++; \
      s->strm->avail_in--; \
      s->strm->total_in_lo32++; \
} \
UInt32 v = (s->bsBuff >> (s->bsLive - (nnn))) & ((1 << (nnn)) - 1); \
s->bsLive -= (nnn); \
vvv = v; \
}

#define GET_UCHAR_001(lll,uuu)                        \
   GET_BITS_001(lll,uuu,8)

#define GET_BIT_001(lll,uuu)                          \
   GET_BITS_001(lll,uuu,1)

#define GET_BITS_010(lll,vvv,nnn) \
case lll: \
s->state = lll; \
{ \
if (s->bsLive < (nnn)) { \
do { \
      if (strm->avail_in == 0) RETURN(BZ_OK); \
      s->bsBuff \
         = (s->bsBuff << 8) | \
           ((UInt32) \
              (*((UChar*)(strm->next_in)))); \
      s->bsLive += 8; \
      strm->next_in++; \
      strm->avail_in--; \
      strm->total_in_lo32++; \
} while (s->bsLive < (nnn)); \
} \
UInt32 v = (s->bsBuff >> (s->bsLive - (nnn))) & ((1 << (nnn)) - 1); \
s->bsLive -= (nnn); \
vvv = v; \
}

#define GET_UCHAR_010(lll,uuu)                        \
   GET_BITS_010(lll,uuu,8)

#define GET_BIT_010(lll,uuu)                          \
   GET_BITS_010(lll,uuu,1)

#define GET_BITS_100(lll,vvv,nnn) \
case lll: \
s->state = lll; \
{ \
if (s->bsLive < (nnn)) { \
do { \
      if (s->strm->avail_in == 0) RETURN(BZ_OK); \
      s->bsBuff \
         = (s->bsBuff << 8) | \
           ((UInt32) \
              (*((UChar*)(s->strm->next_in)))); \
      s->bsLive += 8; \
      s->strm->next_in++; \
      s->strm->avail_in--; \
      s->strm->total_in_lo32++; \
} while (s->bsLive < (nnn)); \
} \
int remaining = s->bsLive - (nnn); \
s->bsLive = remaining; \
vvv = (s->bsBuff >> remaining) & ((1 << (nnn)) - 1); \
}

#define GET_UCHAR_100(lll,uuu)                        \
   GET_BITS_100(lll,uuu,8)

#define GET_BIT_100(lll,uuu)                          \
   GET_BITS_100(lll,uuu,1)

#define GET_MTF_VAL_000(label1,label2,lval)           \
{                                                 \
   if (groupPos == 0) {                           \
      groupNo++;                                  \
      groupPos = BZ_G_SIZE;                       \
      gSel = *((UChar*)((UInt32)s->selector + (UInt32)groupNo));                \
      gMinlen = *((Int32*)((UInt32)s->minLens + ((UInt32)gSel << 2)));                 \
      gLimit = &(s->limit[gSel][0]);              \
      gPerm = &(s->perm[gSel][0]);                \
      gBase = &(s->base[gSel][0]);                \
   }                                              \
   groupPos--;                                    \
   zn = gMinlen;                                  \
   GET_BITS_000(label1, zvec, zn);                    \
   while (1) {                                    \
      if (zvec <= gLimit[zn]) break;              \
      zn++;                                       \
      GET_BIT_000(label2, zj);                        \
      zvec = (zvec << 1) | zj;                    \
   };                                             \
   lval = gPerm[zvec - gBase[zn]];                \
}


#define GET_MTF_VAL_001(label1,label2,lval)           \
{                                                 \
   if (groupPos == 0) {                           \
      groupNo++;                                  \
      groupPos = BZ_G_SIZE;                       \
      gSel = *((UChar*)((UInt32)s->selector + (UInt32)groupNo));                \
      gMinlen = *((Int32*)((UInt32)s->minLens + ((UInt32)gSel << 2)));                 \
      gLimit = &(s->limit[gSel][0]);              \
      gPerm = &(s->perm[gSel][0]);                \
      gBase = &(s->base[gSel][0]);                \
   }                                              \
   groupPos--;                                    \
   zn = gMinlen;                                  \
   GET_BITS_001(label1, zvec, zn);                    \
   while (1) {                                    \
      if (zvec <= gLimit[zn]) break;              \
      zn++;                                       \
      GET_BIT_001(label2, zj);                        \
      zvec = (zvec << 1) | zj;                    \
   };                                             \
   lval = gPerm[zvec - gBase[zn]];                \
}


#define GET_MTF_VAL_010(label1,label2,lval)           \
{                                                 \
   if (groupPos == 0) {                           \
      groupNo++;                                  \
      groupPos = BZ_G_SIZE;                       \
      gSel = *((UChar*)((UInt32)s->selector + (UInt32)groupNo));                \
      gMinlen = *((Int32*)((UInt32)s->minLens + ((UInt32)gSel << 2)));                 \
      gLimit = &(s->limit[gSel][0]);              \
      gPerm = &(s->perm[gSel][0]);                \
      gBase = &(s->base[gSel][0]);                \
   }                                              \
   groupPos--;                                    \
   zn = gMinlen;                                  \
   GET_BITS_010(label1, zvec, zn);                    \
   while (1) {                                    \
      if (zvec <= gLimit[zn]) break;              \
      zn++;                                       \
      GET_BIT_010(label2, zj);                        \
      zvec = (zvec << 1) | zj;                    \
   };                                             \
   lval = gPerm[zvec - gBase[zn]];                \
}


#define GET_MTF_VAL_100(label1,label2,lval)           \
{                                                 \
   if (groupPos == 0) {                           \
      groupNo++;                                  \
      groupPos = BZ_G_SIZE;                       \
      gSel = *((UChar*)((UInt32)s->selector + (UInt32)groupNo));                \
      gMinlen = *((Int32*)((UInt32)s->minLens + ((UInt32)gSel << 2)));                 \
      gLimit = &(s->limit[gSel][0]);              \
      gPerm = &(s->perm[gSel][0]);                \
      gBase = &(s->base[gSel][0]);                \
   }                                              \
   groupPos--;                                    \
   zn = gMinlen;                                  \
   GET_BITS_100(label1, zvec, zn);                    \
   while (1) {                                    \
      if (zvec <= gLimit[zn]) break;              \
      zn++;                                       \
      GET_BIT_100(label2, zj);                        \
      zvec = (zvec << 1) | zj;                    \
   };                                             \
   lval = gPerm[zvec - gBase[zn]];                \
}


/*---------------------------------------------------*/
#define CONCAT_LABEL_I(prefix, state) prefix ## state
#define CONCAT_LABEL(prefix, state) CONCAT_LABEL_I(prefix, state)
#define REFILL_TEST(n) CONCAT_LABEL(read_test_, n)
#define REFILL_MORE(n) CONCAT_LABEL(read_more_, n)
#define REFILL_DONE(n) CONCAT_LABEL(read_done_, n)
#define GET_BIT_NEW(lll,vvv) GET_BITS_NEW(lll,vvv,1)
#define GET_UCHAR_NEW(lll,vvv) GET_BITS_NEW(lll,vvv,8)
#define GET_BITS_NEW(lll,vvv,nnn) \
case lll: s->state = lll; \
REFILL_TEST(lll): \
{ \
    Int32 available = s->bsLive; \
    if (available < (nnn)) goto REFILL_MORE(lll); \
    Int32 left = available - (nnn); \
    UInt32 value = s->bsBuff >> left; \
    s->bsLive = left; \
    vvv = value & ((1 << (nnn)) - 1); \
    goto REFILL_DONE(lll); \
} \
REFILL_MORE(lll): \
    if (s->strm->avail_in == 0) RETURN(BZ_OK); \
    s->bsBuff = (s->bsBuff << 8) | (UInt32)(*((UChar*)s->strm->next_in)); \
    s->bsLive += 8; \
    s->strm->next_in++; \
    s->strm->avail_in--; \
    s->strm->total_in_lo32++; \
    goto REFILL_TEST(lll); \
REFILL_DONE(lll): ;
#define GET_BITS_FIRST(lll,vvv,nnn) \
case lll: s->state = lll; \
REFILL_TEST(lll): \
{ \
    Int32 available = s->bsLive; \
    if (available < (nnn)) goto REFILL_MORE(lll); \
    UInt32 v; \
    v = (s->bsBuff >> (s->bsLive - (nnn))) & ((1 << (nnn)) - 1); \
    s->bsLive -= (nnn); \
    vvv = v; \
    goto REFILL_DONE(lll); \
} \
REFILL_MORE(lll): \
    if (s->strm->avail_in == 0) RETURN(BZ_OK); \
    s->bsBuff = (s->bsBuff << 8) | (UInt32)(*((UChar*)s->strm->next_in)); \
    s->bsLive += 8; \
    s->strm->next_in++; \
    s->strm->avail_in--; \
    s->strm->total_in_lo32++; \
    goto REFILL_TEST(lll); \
REFILL_DONE(lll): ;
#define GET_MTF_VAL_FIRST(label1,label2,lval)           \
{                                                 \
   if (groupPos == 0) {                           \
      groupNo++;                                  \
      groupPos = BZ_G_SIZE;                       \
      gSel = *((UChar*)((UInt32)s->selector + (UInt32)groupNo));                \
      gMinlen = *(Int32*)(((UInt32)gSel << 2) + (UInt32)s->minLens);                 \
      gLimit = &(s->limit[gSel][0]);              \
      gPerm = &(s->perm[gSel][0]);                \
      gBase = &(s->base[gSel][0]);                \
   }                                              \
   groupPos--;                                    \
   zn = gMinlen;                                  \
   GET_BITS_FIRST(label1, zvec, zn);                    \
   while (zvec > gLimit[zn]) {                                    \
      zn++;                                       \
      GET_BIT_NEW(label2, zj);                        \
      zvec = (zvec << 1) | zj;                    \
   };                                             \
   lval = gPerm[zvec - gBase[zn]];                \
}


#define GET_MTF_VAL_RUN(label1,label2,lval)           \
{                                                 \
   if (groupPos == 0) {                           \
      groupNo++;                                  \
      groupPos = BZ_G_SIZE;                       \
      gSel = *((UChar*)((UInt32)s->selector + (UInt32)groupNo));                \
      gMinlen = *(Int32*)(((UInt32)gSel << 2) + (UInt32)s->minLens);                 \
      gLimit = &(s->limit[gSel][0]);              \
      gPerm = &(s->perm[gSel][0]);                \
      gBase = &(s->base[gSel][0]);                \
   }                                              \
   groupPos--;                                    \
   zn = gMinlen;                                  \
   GET_BITS_FIRST(label1, zvec, zn);                    \
   while (zvec > gLimit[zn]) {                                    \
      zn++;                                       \
      GET_BIT_NEW(label2, zj);                        \
      zvec = (zvec << 1) | zj;                    \
   };                                             \
   lval = gPerm[zvec - gBase[zn]];                \
}


#define GET_MTF_VAL_LITERAL(label1,label2,lval)           \
{                                                 \
   if (groupPos == 0) {                           \
      groupNo++;                                  \
      groupPos = BZ_G_SIZE;                       \
      gSel = *(UChar*)((UInt32)s->selector + (UInt32)groupNo);                \
      gMinlen = *(Int32*)(((UInt32)gSel << 2) + (UInt32)s->minLens);                 \
      gLimit = &(s->limit[gSel][0]);              \
      gPerm = &(s->perm[gSel][0]);                \
      gBase = &(s->base[gSel][0]);                \
   }                                              \
   groupPos--;                                    \
   zn = gMinlen;                                  \
   GET_BITS_FIRST(label1, zvec, zn);                    \
   while (zvec > gLimit[zn]) {                                    \
      zn++;                                       \
      GET_BIT_NEW(label2, zj);                        \
      zvec = (zvec << 1) | zj;                    \
   };                                             \
   lval = gPerm[zvec - gBase[zn]];                \
}


Int32 decompress ( DState* s )
{
   UChar      uc;
   Int32      retVal;
   Int32      minLen, maxLen;
   bz_stream* strm = s->strm;

   /* stuff that needs to be saved/restored */
   Int32  i;
   Int32  j;
   Int32  t;
   Int32  alphaSize;
   Int32  EOB;
   Int32  groupNo;
   Int32  groupPos;
   Int32  nextSym;
   Int32  nblockMAX;
   Int32  nblock;
   Int32  es;
   Int32  N;
   Int32  zt;
   Int32  zn; 
   Int32  zvec;
   Int32  gSel;
   Int32  gMinlen;
   Int32* gLimit;
   Int32* gBase;
   Int32* gPerm;
   Int32  nGroups;
   Int32  nSelectors;
   Int32  curr;
   Int32  zj;

   if (s->state == BZ_X_MAGIC_1) {
      /*initialise the save area*/
      s->save_i           = 0;
      s->save_j           = 0;
      s->save_t           = 0;
      s->save_alphaSize   = 0;
      s->save_nGroups     = 0;
      s->save_nSelectors  = 0;
      s->save_EOB         = 0;
      s->save_groupNo     = 0;
      s->save_groupPos    = 0;
      s->save_nextSym     = 0;
      s->save_nblockMAX   = 0;
      s->save_nblock      = 0;
      s->save_es          = 0;
      s->save_N           = 0;
      s->save_curr        = 0;
      s->save_zt          = 0;
      s->save_zn          = 0;
      s->save_zvec        = 0;
      s->save_zj          = 0;
      s->save_gSel        = 0;
      s->save_gMinlen     = 0;
      s->save_gLimit      = NULL;
      s->save_gBase       = NULL;
      s->save_gPerm       = NULL;
   }

   /*restore from the save area*/
   i           = s->save_i;
   j           = s->save_j;
   t           = s->save_t;
   alphaSize   = s->save_alphaSize;
   nGroups     = s->save_nGroups;
   nSelectors  = s->save_nSelectors;
   EOB         = s->save_EOB;
   groupNo     = s->save_groupNo;
   groupPos    = s->save_groupPos;
   nextSym     = s->save_nextSym;
   nblockMAX   = s->save_nblockMAX;
   nblock      = s->save_nblock;
   es          = s->save_es;
   N           = s->save_N;
   curr        = s->save_curr;
   zt          = s->save_zt;
   zn          = s->save_zn; 
   zvec        = s->save_zvec;
   zj          = s->save_zj;
   gSel        = s->save_gSel;
   gMinlen     = s->save_gMinlen;
   gLimit      = s->save_gLimit;
   gBase       = s->save_gBase;
   gPerm       = s->save_gPerm;

   retVal = BZ_OK;

   retVal = BZ_OK;
   switch (s->state) {

      case BZ_X_MAGIC_1: s->blockSize100k = 1;

      if (s->smallDecompress) {
         s->ll16 = (UInt16*)BZALLOC( s->blockSize100k * 100000 * sizeof(UInt16) );
         s->ll4  = (UChar*)BZALLOC( 
                      ((1 + s->blockSize100k * 100000) >> 1) * sizeof(UChar) 
                   );
         if (s->ll16 == NULL || s->ll4 == NULL) RETURN(BZ_MEM_ERROR);
      } else {
         s->tt  = (UInt32*)BZALLOC( s->blockSize100k * 100000 * sizeof(Int32) );
         if (s->tt == NULL) RETURN(BZ_MEM_ERROR);
      }

      GET_UCHAR_NEW(BZ_X_BLKHDR_1, uc);

      if (uc == 0x17) goto stream_end;
      s->currBlockNo++;

      GET_BITS_NEW(BZ_X_RANDBIT, s->blockRandomised, 1);

      s->origPtr = 0;
      GET_UCHAR_NEW(BZ_X_ORIGPTR_1, uc);
      s->origPtr = (s->origPtr << 8) | ((Int32)uc);
      GET_UCHAR_NEW(BZ_X_ORIGPTR_2, uc);
      s->origPtr = (s->origPtr << 8) | ((Int32)uc);
      GET_UCHAR_NEW(BZ_X_ORIGPTR_3, uc);
      s->origPtr = (s->origPtr << 8) | ((Int32)uc);


      /*--- Receive the mapping table ---*/
      for (i = 0; i < 16; i++) {
         GET_BIT_NEW(BZ_X_MAPPING_1, uc);
         if (uc == 1) 
            *((Bool*)(((UInt32)i << 2) + (UInt32)s->inUse16)) = True; else 
            *((Bool*)(((UInt32)i << 2) + (UInt32)s->inUse16)) = False;
      }

      for (i = 0; i < 256; i++) s->inUse[i] = False;

      for (i = 0; i < 16; i++)
         if (*((Bool*)(((UInt32)i << 2) + (UInt32)s->inUse16)))
            for (j = 0; j < 16; j++) {
               GET_BIT_NEW(BZ_X_MAPPING_2, uc);
               if (uc == 1) *((Bool*)((UInt32)s->inUse + (UInt32)(i * 16 + j) * sizeof(Bool))) = True;
            }
      makeMaps_d ( s );
      alphaSize = s->nInUse+2;

      /*--- Now the selectors ---*/
      GET_BITS_NEW(BZ_X_SELECTOR_1, nGroups, 3);
      GET_BITS_NEW(BZ_X_SELECTOR_2, nSelectors, 15);
      for (i = 0; i < nSelectors; i++) {
         j = 0;
         while (True) {
            GET_BIT_NEW(BZ_X_SELECTOR_3, uc);
            if (uc == 0) break;
            j++;
            if (j > 5) RETURN(BZ_DATA_ERROR);
         }
         *(UChar*)((UInt32)s->selectorMtf + (UInt32)i) = j;
      }

      /*--- Undo the MTF values for the selectors. ---*/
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

      /*--- Now the coding tables ---*/
      for (t = 0; t < nGroups; t++) {
         GET_BITS_NEW(BZ_X_CODING_1, curr, 5);
         for (i = 0; i < alphaSize; i++) {
            UInt32 rowPart;
            while (True) {
               if (curr < 1 || curr > 20) RETURN(BZ_DATA_ERROR);
               GET_BIT_NEW(BZ_X_CODING_2, uc);
               rowPart = (UInt32)t << 7; if (uc == 0) break;
               GET_BIT_NEW(BZ_X_CODING_3, uc);
               if (uc == 0) curr++; else curr--;
            }
            asm("nop"); UChar* row = (UChar*)((UInt32)s->len + ((rowPart + (UInt32)t) << 1)); row[i] = curr;
         }
      }

      /*--- Create the Huffman decoding tables ---*/
      for (t = 0; t < nGroups; t++) {
         minLen = 32;
         maxLen = 0;
         for (i = 0; i < alphaSize; i++) {
            if (s->len[t][i] > maxLen) maxLen = s->len[t][i];
            if (s->len[t][i] < minLen) minLen = s->len[t][i];
         }
         BZ2_hbCreateDecodeTables ( 
            &(s->limit[t][0]), 
            &(s->base[t][0]), 
            &(s->perm[t][0]), 
            &(s->len[t][0]),
            minLen, maxLen, alphaSize
         );
         s->minLens[t] = minLen;
      }

      /*--- Now the MTF values ---*/

      EOB      = s->nInUse+1;
      nblockMAX = 100000 * s->blockSize100k;
      groupNo  = -1;
      groupPos = 0;

      for (i = 0; i <= 255; i++) s->unzftab[i] = 0;

      /*-- MTF init --*/
      {
         Int32 ii, jj, kk;
         kk = MTFA_SIZE-1;
         for (ii = 256 / MTFL_SIZE - 1; ii >= 0; ii--) {
            for (jj = MTFL_SIZE-1; jj >= 0; jj--) {
               s->mtfa[kk] = (UChar)(ii * MTFL_SIZE + jj);
               kk--;
            }
            s->mtfbase[ii] = kk + 1;
         }
      }
      /*-- end MTF init --*/

      nblock = 0;
      GET_MTF_VAL_FIRST(BZ_X_MTF_1, BZ_X_MTF_2, nextSym);

      while (True) {

         if (nextSym == EOB) break;

         if (nextSym == BZ_RUNA || nextSym == BZ_RUNB) {

            es = -1;
            N = 1;
            do {
               if (nextSym == BZ_RUNA) es = es + (0+1) * N; else
               if (nextSym == BZ_RUNB) es = es + (1+1) * N;
               N = N * 2;
               GET_MTF_VAL_RUN(BZ_X_MTF_3, BZ_X_MTF_4, nextSym);
            }
               while (nextSym == BZ_RUNA || nextSym == BZ_RUNB);

            es++;
            uc = *((UChar*)((UInt32)s->seqToUnseq + *(UChar*)((UInt32)s->mtfa + (UInt32)*(Int32*)((UInt32)s->mtfbase))));
            *(Int32*)(((UInt32)uc << 2) + (UInt32)s->unzftab) += es;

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

            if (nblock > nblockMAX) RETURN(BZ_DATA_ERROR);
            continue;

         } else {

            if (nblock > nblockMAX) RETURN(BZ_DATA_ERROR);

            /*-- uc = MTF ( nextSym-1 ) --*/
            {
               Int32 ii, jj, kk, pp, lno, off;
               UInt32 nn;
               nn = (UInt32)(nextSym - 1);

               if (nn < MTFL_SIZE) {
                  /* avoid general-case expense */
                  pp = *(Int32*)((UInt32)s->mtfbase);
                  Int32 zz = 0; UInt32 offset = (UInt32)s->mtfa + (UInt32)pp; uc = ((UChar*)offset + zz)[nn];
                  while (nn > 3) {
                     Int32 z = pp+nn;
                     s->mtfa[(z)  ] = s->mtfa[(z)-1];
                     s->mtfa[(z)-1] = s->mtfa[(z)-2];
                     s->mtfa[(z)-2] = s->mtfa[(z)-3];
                     s->mtfa[(z)-3] = s->mtfa[(z)-4];
                     nn -= 4;
                  }
                  while (nn > 0) { 
                     s->mtfa[(pp+nn)] = s->mtfa[(pp+nn)-1]; nn--; 
                  };
                  UInt32 base = (UInt32)s + 4520; *(UChar*)(base + (UInt32)pp) = uc;
               } else { 
                  /* general case */

                  lno = nn / MTFL_SIZE;
                  UInt32 stride = (UInt32)lno * 4;
                  off = nn % MTFL_SIZE;

                  Int32 first = (*(Int32*)((UInt32)s->mtfbase + stride));
                  pp = first + off;
                  UInt32 bytes = (UInt32)s + 4520; uc = *(UChar*)(bytes + (UInt32)pp);
                  while (pp > *(Int32*)((UInt32)s + stride + 8616)) { *(UChar*)((UInt32)s + (UInt32)pp + 4520) = *(UChar*)((UInt32)s + (UInt32)pp + 4519); --pp; }
                  ++(*(Int32*)((UInt32)s->mtfbase + stride));
                  while (lno > 0) {
                     UInt32 row = (UInt32)s + stride;
                     --lno; stride -= 4;
                     --*(Int32*)(row + 8616);
                     
                     Int32 tail = *(Int32*)(row + 8612);
                     Int32 dest = *(Int32*)(row + 8616);
                     *(UChar*)((UInt32)s + (UInt32)dest + 4520) = *(UChar*)((UInt32)s + (UInt32)tail + 4535);
                     
                  }
                   --s->mtfbase[0]; *(UChar*)((UInt32)s->mtfbase[0] + (UInt32)s->mtfa) = uc;
                  if (s->mtfbase[0] == 0) {
                     kk = MTFA_SIZE-1;

                     ii = 15; UInt32 rowOffset = 60;
                     for (; ii >= 0; --ii) {
                        jj = 15;
                        
                        
                        for (; jj >= 0; --jj) {
                           UInt32 row = (UInt32)s + rowOffset; Int32 head = *(Int32*)(row + 8616);
                           *(UChar*)((UInt32)s + (UInt32)kk + 4520) = *(UChar*)((UInt32)((UChar*)((UInt32)s + (UInt32)head) + jj) + 4520);
                           --kk;
                        }
                        UInt32 row = (UInt32)s + rowOffset; *(Int32*)(row + 8616) = kk + 1;
                        rowOffset -= 4;
                     }
                  }
               }
            }
            /*-- end uc = MTF ( nextSym-1 ) --*/

            (*(Int32*)((UInt32)s->unzftab + ((UInt32)(*((UChar*)((UInt32)s + 4264 + (UInt32)uc))) << 2)))++;
            if (s->smallDecompress)
               s->ll16[nblock] = (UInt16)(*((UChar*)((UInt32)s->seqToUnseq + (UInt32)uc))); else
               s->tt[nblock]   = (UInt32)(*((UChar*)((UInt32)s->seqToUnseq + (UInt32)uc)));
            nblock++;

            GET_MTF_VAL_LITERAL(BZ_X_MTF_5, BZ_X_MTF_6, nextSym);
            continue;
         }
      }

      /* Now we know what nblock is, we can do a better sanity
         check on s->origPtr.
      */

      s->state_out_len = 0;
      s->state_out_ch  = 0;
      BZ_INITIALISE_CRC ( s->calculatedBlockCRC );
      s->state = BZ_X_OUTPUT;
      if (s->verbosity >= 2) VPrintf0 ( "rt+rld" );

      /*-- Set up cftab to facilitate generation of T^(-1) --*/
      s->cftab[0] = 0;
      for (i = 1; i <= 256; i++) s->cftab[i] = s->unzftab[i-1];
      for (i = 1; i <= 256; i++) s->cftab[i] += s->cftab[i-1];

      if (s->smallDecompress) {

         /*-- Make a copy of cftab, used in generation of T --*/
         for (i = 0; i <= 256; i++) s->cftabCopy[i] = s->cftab[i];

         /*-- compute the T vector --*/
         for (i = 0; i < nblock; i++) {
            uc = (UChar)(s->ll16[i]);
            SET_LL(i, s->cftabCopy[uc]);
            s->cftabCopy[uc]++;
         }

         /*-- Compute T^(-1) by pointer reversal on T --*/
         i = s->origPtr;
         j = GET_LL(i);
         do {
            Int32 tmp = GET_LL(j);
            SET_LL(j, i);
            i = j;
            j = tmp;
         }
            while (i != s->origPtr);

         s->tPos = s->origPtr;
         s->nblock_used = 0;
         if (s->blockRandomised) {
            BZ_RAND_INIT_MASK;
            BZ_GET_SMALL(s->k0); s->nblock_used++;
            BZ_RAND_UPD_MASK; s->k0 ^= BZ_RAND_MASK; 
         } else {
            BZ_GET_SMALL(s->k0); s->nblock_used++;
         }

      } else {

         /*-- compute the T^(-1) vector --*/
         for (i = 0; i < nblock; i++) {
            uc = (UChar)(s->tt[i] & 0xff);
            s->tt[s->cftab[uc]] |= (i << 8);
            s->cftab[uc]++;
         }

         s->tPos = s->tt[s->origPtr] >> 8;
         s->nblock_used = 0;
         if (s->blockRandomised) {
            BZ_RAND_INIT_MASK;
            BZ_GET_FAST(s->k0); s->nblock_used++;
            BZ_RAND_UPD_MASK; s->k0 ^= BZ_RAND_MASK; 
         } else {
            BZ_GET_FAST(s->k0); s->nblock_used++;
         }

      }

      RETURN(BZ_OK);



      default: break;
   }



   goto save_state_and_return;
stream_end:
   s->state = BZ_X_IDLE;
   retVal = BZ_STREAM_END;
   save_state_and_return:

   s->save_i           = i;
   s->save_j           = j;
   s->save_t           = t;
   s->save_alphaSize   = alphaSize;
   s->save_nGroups     = nGroups;
   s->save_nSelectors  = nSelectors;
   s->save_EOB         = EOB;
   s->save_groupNo     = groupNo;
   s->save_groupPos    = groupPos;
   s->save_nextSym     = nextSym;
   s->save_nblockMAX   = nblockMAX;
   s->save_nblock      = nblock;
   s->save_es          = es;
   s->save_N           = N;
   s->save_curr        = curr;
   s->save_zt          = zt;
   s->save_zn          = zn;
   s->save_zvec        = zvec;
   s->save_zj          = zj;
   s->save_gSel        = gSel;
   s->save_gMinlen     = gMinlen;
   s->save_gLimit      = gLimit;
   s->save_gBase       = gBase;
   s->save_gPerm       = gPerm;

   return retVal;   
}


/*-------------------------------------------------------------*/
/*--- end                                      decompress.c ---*/
/*-------------------------------------------------------------*/
