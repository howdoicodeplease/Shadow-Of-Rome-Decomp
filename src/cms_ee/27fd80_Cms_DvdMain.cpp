#pragma opt_dead_code off
#include "include/vu0.h"
// Recovered from cms_ee.c: Cms_DvdMain at 0x27fd80, 4728 bytes.
// Per-frame DVD streaming driver: advances the two file-load streams
// (open/size, queue sector reads, wait), runs the movie stream, then steps
// each of the six BGM streams. On-memory streams go to Cms_OnMemoryStream;
// DVD streams search/read sectors, parse the header, DMA blocks to the IOP
// and double-buffer decoded data, like the on-memory state machine.

#ifndef RECOVERED_CMS_DVDMAIN_CPP
#define RECOVERED_CMS_DVDMAIN_CPP

struct CMS_EE_SEND_DATA {
    unsigned char m0;
    unsigned char m1;
    unsigned short m2;
    int m4;
    int m8;
    int mC;
};

struct CMS_HEADER {
    unsigned char _pad_0[4];
    unsigned short m4;              // +0x4
    unsigned short m6;              // +0x6
    unsigned char _pad_8[8];
    int m10;                        // +0x10
    int m14;                        // +0x14
    short m18;                      // +0x18
    short m1A;                      // +0x1a
    int m1C;                        // +0x1c
    int m20;                        // +0x20
};

struct CMS_LOAD_HANDLE {
    unsigned char _pad_0[2];
    signed char m2;                 // +0x2
};

struct CMS_DMA {
    int data;                       // +0x0
    int addr;                       // +0x4
    int size;                       // +0x8
    int mode;                       // +0xc
};

struct CMS_BGM_STREAM {
    unsigned char _pad_0;
    unsigned char m1;               // +0x1
    unsigned char _pad_2[2];
    CMS_LOAD_HANDLE *m4;            // +0x4
    unsigned char m8;               // +0x8
    unsigned char m9;               // +0x9
    unsigned short mA;              // +0xa
    unsigned char mC;               // +0xc
    unsigned char mD;               // +0xd
    unsigned char mE;               // +0xe
    unsigned char mF;               // +0xf
    unsigned char m10;              // +0x10
    unsigned char _pad_11[7];
    unsigned short *m18;            // +0x18
    unsigned short *m1C;            // +0x1c
    unsigned int m20;               // +0x20
    int m24;                        // +0x24
    char mName[0x60];               // +0x28
    unsigned char mCmd[16];         // +0x88
    unsigned char mCmdRead;         // +0x98
    unsigned char _pad_99;
    unsigned char mCmdNum;          // +0x9a
    unsigned char mFlag;            // +0x9b
    unsigned char _pad_9c[8];
    int mA4;                        // +0xa4
    unsigned char _pad_a8[8];
    CMS_DMA mDma;                   // +0xb0
    int mC0;                        // +0xc0
    unsigned short mC4;             // +0xc4
    unsigned char _pad_c6[2];
    int mC8;                        // +0xc8
    unsigned int mCC;               // +0xcc
    unsigned short mD0;             // +0xd0
    unsigned short mD2;             // +0xd2
    int mD4;                        // +0xd4
    unsigned short mD8;             // +0xd8
    unsigned char _pad_da[2];
    int mDC;                        // +0xdc
    unsigned int mE0;               // +0xe0
    int mE4;                        // +0xe4
    unsigned short *mE8;            // +0xe8
    unsigned short *mEC;            // +0xec
    unsigned char _pad_f0[8];
    int mF8;                        // +0xf8
    unsigned char _pad_fc[4];
    int m100;                       // +0x100
    int m104;                       // +0x104
    signed char m108;               // +0x108
    unsigned char m109;             // +0x109
    short m10A;                     // +0x10a
    unsigned char _pad_10c[0x2c];
    int m138;                       // +0x138
    int m13C;                       // +0x13c
    int m140;                       // +0x140
    int m144;                       // +0x144
    short m148;                     // +0x148
    short m14A;                     // +0x14a
    int m14C;                       // +0x14c
    int m150;                       // +0x150
    int m154;                       // +0x154
    int m158;                       // +0x158
};

struct CMS_LOAD_STR {
    unsigned char _pad_0[4];
    CMS_LOAD_HANDLE *m4;            // +0x4
    unsigned char _pad_8[2];
    unsigned short mA;              // +0xa
    unsigned char mC;               // +0xc
    unsigned char mD;               // +0xd
    unsigned char _pad_e[2];
    unsigned char m10;              // +0x10
    unsigned char _pad_11[3];
    int m14;                        // +0x14
    unsigned char *m18;             // +0x18
    unsigned char _pad_1c[4];
    unsigned int m20;               // +0x20
    int m24;                        // +0x24
    char mName[0x60];               // +0x28
};

struct CMS_TOC {
    int mLsn;                       // +0x0
    unsigned int mSize;             // +0x4
};

struct CMS_MOVIE_STREAM;

struct CMS_BGM_BUF {
    int mState;                     // +0x0
    int mSize;                      // +0x4
    int mAddr;                      // +0x8
};

extern "C" void retail_cms_enter();
extern "C" void retail_cms_leave();
extern "C" CMS_EE_SEND_DATA* Cms_SendDataStack[];
extern "C" volatile int Cms_SendDataCnt __attribute__((section(".sdata")));
extern void *DAT_00524668;
extern unsigned char DAT_00526960[];
extern volatile int DAT_00524670[];
extern volatile int DAT_00524690[];
extern CMS_BGM_BUF DAT_005248c0[];
extern CMS_TOC *DAT_00524180[];
extern CMS_LOAD_STR DAT_005251d0[];
extern CMS_BGM_STREAM DAT_005249a0[];
extern CMS_MOVIE_STREAM DAT_005252e0;
extern unsigned char DAT_00524667;
extern int DAT_004b1d00 __attribute__((section(".sdata")));
extern CMS_LOAD_HANDLE *DAT_00525dd0[];

extern "C" void ext_0010ed20(void *);
extern "C" void ext_0010ed00(void *);
extern "C" int ext_00112c28(void *, unsigned int, int, void *, int, int,
                            int, int, int);
extern "C" void ext_0010f5d8(void *, void *);
extern "C" int ext_0010f0a0(CMS_DMA *, int);
extern "C" int ext_0010f080(int);

extern "C" int ext_00114068(char *, int);
extern "C" int ext_00114470(int, int, int);
extern "C" int ext_001142f8(int);

CMS_LOAD_HANDLE *Cms_GetLoadHandle(int, CMS_BGM_STREAM *, int, char *, int);
int Cms_StrSetLoadReqData(CMS_LOAD_HANDLE *, unsigned char *, unsigned int, unsigned short);
void Cms_MovieStream(CMS_MOVIE_STREAM *);
void Cms_OnMemoryStream(CMS_BGM_STREAM *);
int Cms_ReadSect(CMS_BGM_STREAM *, int);
int CmsStrLoadQueMain();
int Cms_BgmCommand(CMS_BGM_STREAM *str);
int Cms_StrDecode(CMS_BGM_STREAM *str, int size);

static inline CMS_EE_SEND_DATA* Cms_PulSendData()
{
    retail_cms_enter();
    const int next = --Cms_SendDataCnt;
    if (next < 0) {
        // EE break 0, whose mnemonic is unavailable in CodeWarrior inline asm.
        EeBreak();
    }
    CMS_EE_SEND_DATA* item = Cms_SendDataStack[Cms_SendDataCnt];
    retail_cms_leave();
    return item;
}

#define CMS_RPC_IOP(cmd, data, size, ii) \
    do { \
        ext_0010ed20(DAT_00524668); \
        ii = 0; \
        do { \
            if (ext_00112c28(DAT_00526960, cmd, 0, data, size, 0, 0, 0, 0) == 0) \
                break; \
            ii++; \
        } while (ii < 5); \
        ext_0010ed00(DAT_00524668); \
    } while (0)

static inline void Cms_PushSendData(CMS_EE_SEND_DATA *item)
{
    retail_cms_enter();
    Cms_SendDataStack[Cms_SendDataCnt] = item;
    Cms_SendDataCnt++;
    retail_cms_leave();
}

static inline int Cms_BgmEmpty(CMS_BGM_STREAM *str)
{
    return (str->mCmdNum != 0) ^ 1;
}

static inline unsigned char Cms_BgmGetCommand(CMS_BGM_STREAM *str)
{
    unsigned char cmd;

    cmd = 0;
    retail_cms_enter();
    if (!Cms_BgmEmpty(str)) {
        str->mCmdNum--;
        cmd = str->mCmd[str->mCmdRead];
        if (++str->mCmdRead >= 16) {
            str->mCmdRead = 0;
        }
    }
    retail_cms_leave();
    return cmd;
}

static inline int Cms_ReqStatus(CMS_LOAD_HANDLE *req)
{
    if (req == 0) {
        return 1;
    }
    if (req->m2 < 0) {
        return -1;
    }
    return req->m2 != 3;
}

static inline void Cms_ReleaseLoadHandle(CMS_LOAD_HANDLE **slot, CMS_LOAD_HANDLE *req)
{
    if (req->m2 == 3) {
        *slot = 0;
        req->m2 = 0;
        DAT_00525dd0[DAT_004b1d00] = req;
        DAT_004b1d00 = DAT_004b1d00 + 1;
    }
}

static int Cms_SearchSect(CMS_BGM_STREAM* handle, int search_cnt)
{

  int bVar1;
  unsigned short uVar2;
  unsigned short uVar3;
  unsigned int uVar4;
  void *pvVar5;
  void *pvVar6;
  int iVar7;
  long lVar8;
  long lVar9;
  int iVar10;
  int iVar11;
  
  uVar2 = *(unsigned short *)(((char*)handle + 0xd8));
  iVar7 = 0;
  lVar8 = (long)*(short *)(((char*)handle + 0x10a));
  iVar10 = (int)*(short *)(((char*)handle + 0x10a));
  if ((uVar2 & 0x2000) == 0) {
    uVar3 = *(unsigned short *)(((char*)handle + 0xc4));
    if (uVar3 != 0) {
      if ((uVar2 & 0x4000) == 0) {
        uVar4 = *(int *)(((char*)handle + 0x144)) * (unsigned int)uVar3;
      }
      else {
        uVar4 = *(int *)(((char*)handle + 0x144)) * (unsigned int)uVar3 >> 2;
      }
      iVar11 = uVar4 + 0x80;
      if (iVar11 < 0) {
        iVar11 = uVar4 + 0x87f;
      }
      if (iVar11 >> 0xb < iVar10 + search_cnt) {
        search_cnt = ((iVar11 >> 0xb) - iVar10) + 1;
        lVar8 = -1;
        if (search_cnt < 1) {
          *(unsigned char *)(((char*)handle + 0x108)) = 0;
          return 0;
        }
      }
    }
    *(int *)(((char*)handle + 0x120)) = iVar10;
    *(short *)(((char*)handle + 0x130)) = (short)search_cnt;
    if (-1 < lVar8) {
      lVar8 = (long)((int)lVar8 + search_cnt);
    }
  }
  else {
    if ((uVar2 & 0x4000) == 0) {
      uVar4 = *(int *)(((char*)handle + 0x140)) * (unsigned int)*(unsigned short *)(((char*)handle + 0xc4));
    }
    else {
      uVar4 = *(int *)(((char*)handle + 0x140)) * (unsigned int)*(unsigned short *)(((char*)handle + 0xc4)) >> 2;
    }
    iVar11 = uVar4 + 0x80;
    *(int *)(((char*)handle + 0x120)) = iVar10;
    iVar10 = 0;
    *(unsigned short *)(((char*)handle + 0x130)) = 0;
    lVar9 = lVar8;
    if (0 < search_cnt) {
      if (iVar11 < 0) {
        iVar11 = uVar4 + 0x87f;
      }
      pvVar5 = (void*)((void*)handle);
      pvVar6 = (void*)((void*)handle);
      while( true ) {
        lVar9 = (long)((int)lVar9 + 1);
        *(short *)(((char*)pvVar6 + 0x130)) = *(short *)(((char*)pvVar6 + 0x130)) + 1;
        if (lVar9 == lVar8) break;
        if (iVar11 >> 0xb < lVar9) {
          if ((*(unsigned short *)(((char*)handle + 0xd8)) & 0x4000) == 0) {
            uVar4 = *(int *)(((char*)handle + 0x13c)) * (unsigned int)*(unsigned short *)(((char*)handle + 0xc4));
          }
          else {
            uVar4 = *(int *)(((char*)handle + 0x13c)) * (unsigned int)*(unsigned short *)(((char*)handle + 0xc4)) >> 2;
          }
          uVar4 = uVar4 + 0x80 >> 0xb;
          lVar9 = (long)(int)uVar4;
          if ((search_cnt + -1 <= iVar10) || (2 < iVar7)) goto LAB_0027f638;
          *(unsigned int *)(((char*)pvVar5 + 0x124)) = uVar4;
          iVar7 = iVar7 + 1;
          *(unsigned short *)(((char*)pvVar6 + 0x132)) = 0;
          pvVar5 = (void*)((void *)(((char*)pvVar5 + 4)));
          pvVar6 = (void*)((void *)(((char*)pvVar6 + 2)));
        }
        iVar10 = iVar10 + 1;
        if (search_cnt <= iVar10) goto LAB_0027f638;
      }
      search_cnt = iVar10 + 1;
    }
LAB_0027f638:
    bVar1 = lVar9 == lVar8;
    lVar8 = lVar9;
    if (bVar1) {
      lVar8 = -1;
    }
  }
  *(short *)(((char*)handle + 0x10a)) = (short)lVar8;
  if (*(short *)(((char*)handle + 0x10a)) < 0) {
    *(unsigned short *)(((char*)handle + 0xd8)) = *(unsigned short *)(((char*)handle + 0xd8)) | 0x800;
  }
  *(char *)(((char*)handle + 0x10c)) = (char)iVar7 + '\x01';
  return search_cnt;

}

static inline int Cms_FileSize(char *name)
{
    int fd;
    int size;

    fd = ext_00114068(name, 1);
    size = ext_00114470(fd, 0, 2);
    ext_001142f8(fd);
    return size;
}

void Cms_DvdMain()
{
    CMS_LOAD_STR *load;
    CMS_HEADER *header;
    int cnt;
    int ofs;
    int ret;
    int size;
    unsigned char cmd;
    CMS_EE_SEND_DATA *pData0;
    CMS_EE_SEND_DATA *pData1;
    CMS_EE_SEND_DATA *pData2;
    CMS_EE_SEND_DATA *pData3;
    CMS_EE_SEND_DATA *pData4;
    CMS_EE_SEND_DATA *pData5;
    int rpc_i0;
    int rpc_i1;
    int rpc_i2;
    int rpc_i3;
    int rpc_i4;
    int rpc_i5;
    int rpc_i6;
    int *pAddr;
    int cnt2;
    CMS_BGM_STREAM *handle;

    for (cnt = 0; cnt < 2; cnt++) {
        load = &DAT_005251d0[cnt];
        switch (load->mC) {
        case 1:
            load->mC = 2;
            load->mA = 4;
            load->m14 = 0;
            if (load->m24 < 0) {
                load->m20 = (Cms_FileSize(load->mName) + 2047) / 2048;
                if (load->m20 == 0) {
                    load->mC = 6;
                    break;
                }
            } else {
                load->m20 = DAT_00524180[load->m10][load->m24].mSize;
            }
        case 2:
            if (load->m24 < 0) {
                Cms_GetLoadHandle(2, (CMS_BGM_STREAM *)load, -1, load->mName, 0);
            } else {
                Cms_GetLoadHandle(2, (CMS_BGM_STREAM *)load, load->m24, 0, load->m10);
            }
            cnt = load->m20 - load->m14;
            if (cnt >= 640) {
                cnt = 512;
            }
            if (Cms_StrSetLoadReqData(load->m4, load->m18 + (load->m14 << 11), load->m14, cnt) != 0) {
                load->m4->m2 = 1;
            }
            load->mC = 4;
            load->m14 += cnt;
        case 4:
            if (Cms_ReqStatus(load->m4) < 0) {
                break;
            }
            if (Cms_ReqStatus(load->m4) != 0) {
                break;
            }
            Cms_ReleaseLoadHandle(&load->m4, load->m4);
            if (load->m14 < load->m20) {
                load->mC = 2;
                load->mD = 0;
            } else {
                load->mA = 0;
                load->mC = 0;
                load->mD = 0;
            }
            break;
        case 6:
            load->mA = 0;
            load->mC = 0;
            load->mD = 0;
            break;
        }
    }
    Cms_MovieStream(&DAT_005252e0);

    for (cnt2 = 0; cnt2 < 6; cnt2++) {
        handle = &DAT_005249a0[cnt2];
        if (handle->m9 == 3) {
            Cms_OnMemoryStream(handle);
            continue;
        }
        switch (handle->mC) {
        case 0:
            while ((cmd = Cms_BgmGetCommand(handle)) != 1) {
                if (cmd == 0) {
                    break;
                }
            }
            if (cmd != 1) {
                break;
            }
            handle->m24 = handle->mA4;
            handle->mC = 2;
            handle->mD = 0;
        case 2:
            handle->m1 = 1;
            handle->mC = 3;
            handle->mA = 1;
            handle->mD8 = 0;
            handle->mC4 = 0;
            handle->mD0 = 0;
            handle->mD2 = 0;
            handle->m104 = 0;
        case 3:
            switch (handle->mD) {
            case 0:
                handle->mD++;
                handle->mE8 = handle->m18;
                handle->m109 = 0;
                handle->mD4 = 128;
                handle->mE4 = 0;
                handle->m108 = 0;
                handle->mE8 = handle->m18;
                handle->m10A = 0;
                handle->m138 = 0;
                handle->m14C = 0;
                handle->m150 = 0;
                handle->m154 = 0;
                handle->m158 = 0;
                if (handle->m24 < 0) {
                    size = (Cms_FileSize(handle->mName) + 2047) / 2048;
                    if (size == 0) {
                        handle->mA = 0;
                        handle->mC = 0;
                        handle->mD = 0;
                        handle->mFlag = 0;
                        break;
                    }
                } else {
                    size = DAT_00524180[handle->m10][handle->m24].mSize;
                }
                if ((unsigned int)size >= handle->m20 >> 11) {
                    size = handle->m20 >> 11;
                }
                ret = Cms_SearchSect(handle, size);
                if (ret != 0) {
                    Cms_ReadSect(handle, ret);
                }
                handle->m100 = ret << 11;
                break;
            case 1:
                ret = Cms_ReqStatus(handle->m4);
                if (ret < 0) {
                    Cms_ReleaseLoadHandle(&handle->m4, handle->m4);
                    handle->mC = 7;
                    handle->mD = 0;
                    break;
                }
                if (ret != 0) {
                    break;
                }
                Cms_ReleaseLoadHandle(&handle->m4, handle->m4);
                handle->mD++;
                handle->m104 += (unsigned int)handle->m100;
                handle->m100 = 0;
                header = (CMS_HEADER *)handle->m18;
                handle->mD8 |= (unsigned short)((header->m4 - 1) << 12);
                handle->mD8 |= (unsigned short)(header->m6 << 14);
                handle->mC8 = header->m1C;
                handle->mCC = header->m20;
                handle->m138 = 0;
                handle->m13C = header->m10;
                handle->m140 = header->m14;
                handle->m148 = header->m18;
                handle->m14A = header->m1A;
                if (handle->mD8 & 0x1000) {
                    handle->mC4 = 4;
                } else {
                    handle->mC4 = 2;
                }
                ret = Cms_BgmCommand(handle);
                if (ret < 0) {
                    break;
                }
                if (handle->m13C == -1) {
                    handle->m13C = 0;
                    handle->m148 = 0;
                    handle->m14A = 0;
                }
                if (handle->m140 == -1) {
                    handle->mD8 &= ~0x2000;
                    handle->m140 = handle->mC8 & ~1;
                }
                handle->m144 = header->m1C;
                break;
            case 2:
                if (handle->mFlag & 0x40) {
                    handle->mC = 7;
                    handle->mD = 0;
                    break;
                }
                handle->mEC = handle->mE8;
                handle->mD++;
                Cms_StrDecode(handle, 0);
                break;
            case 3:
                handle->mD++;
                handle->mDma.data = handle->mDC;
                handle->mDma.addr = DAT_00524670[cnt2];
                handle->mDma.size = DAT_00524690[cnt2] / 2;
                handle->mDma.mode = 0;
                ext_0010f5d8((void *)handle->mDC,
                             (char *)handle->mDC + ((DAT_00524690[cnt2] / 2) & ~1));
                handle->mC0 = ext_0010f0a0(&handle->mDma, 1);
            case 4:
                if (ext_0010f080(handle->mC0) >= 0) {
                    break;
                }
                handle->mD++;
            case 5:
                ret = Cms_BgmCommand(handle);
                if (ret < 0) {
                    break;
                }
                if (!(handle->mFlag & 0x80)) {
                    break;
                }
                handle->mA = 4;
                handle->mC = 4;
                handle->mD = 0;
                handle->mE = 0;
                handle->mF = 0;
                handle->m109 = 1;
                handle->mE4 = 0;
                handle->mD = 1;
                pData0 = Cms_PulSendData();
                pData0->m0 = cnt2;
                pData0->m1 = 5;
                pData0->m2 = handle->mCC;
                pData0->m4 = handle->mDma.size;
                CMS_RPC_IOP(0x30000, pData0, 16, rpc_i0);
                pData0->m0 = cnt2;
                pData0->m1 = 10;
                pData0->m4 = handle->mD0;
                CMS_RPC_IOP(0x30000, pData0, 16, rpc_i1);
                Cms_PushSendData(pData0);
                Cms_StrDecode(handle, handle->mE0 >> 2);
                break;
            }
            break;
        case 4:
            ret = Cms_BgmCommand(handle);
            if (ret < 0) {
                break;
            }
            if (handle->mD0 != handle->mD2) {
                handle->mD2 = handle->mD0;
                pData1 = Cms_PulSendData();
                pData1->m0 = handle->m8;
                pData1->m1 = 10;
                pData1->m4 = handle->mD0;
                CMS_RPC_IOP(0x30000, pData1, 16, rpc_i2);
                Cms_PushSendData(pData1);
            }
            ofs = cnt2 * 12;
            if (*(int *)((char *)&DAT_005248c0[0].mState + ofs) == 2) {
                goto stop;
            }
            if (handle->mD == 1) {
                ret = Cms_StrDecode(handle, handle->mE0 >> 2);
                if (ret != 0) {
                    if (ret > 0) {
                        if (handle->mE0 != handle->mE4 && handle->m10A >= 0) {
                            break;
                        }
                    } else {
                        handle->mF++;
                        handle->mA = 16;
                    }
                    handle->mD = 2;
                    ext_0010f5d8((unsigned short *)handle->mDC + ((handle->m109 << 15) >> 1),
                                 (unsigned short *)handle->mDC + ((handle->m109 << 15) >> 1) + 0x4000);
                }
            }
            if (handle->mD == 2 && *(int *)((char *)&DAT_005248c0[0].mSize + ofs) > 0 &&
                (pAddr = (int *)((char *)&DAT_005248c0[0].mAddr + ofs), handle->mDma.addr != *pAddr)) {
                if (handle->mF != 0) {
                    pData2 = Cms_PulSendData();
                    pData2->m0 = cnt2;
                    pData2->m1 = 6;
                    pData2->m4 = (handle->mE4 & 0x7fffffff) << 2;
                    CMS_RPC_IOP(0x30000, pData2, 16, rpc_i3);
                    Cms_PushSendData(pData2);
                }
                handle->mDma.data = handle->mDC + (handle->m109 << 15);
                handle->mDma.addr = *pAddr;
                handle->mDma.size = *(int *)((char *)&DAT_005248c0[0].mSize + ofs);
                handle->mDma.mode = 0;
                handle->mC0 = ext_0010f0a0(&handle->mDma, 1);
                handle->mD = 0;
                handle->mE4 = 0;
                handle->m109 ^= 1;
            }
            if (handle->mD == 0 && ext_0010f080(handle->mC0) < 0) {
                if (handle->mA == 16) {
                    handle->mC = 9;
                    handle->mD = 0;
                } else {
                    handle->mD = 1;
                }
                pData3 = Cms_PulSendData();
                pData3->m0 = cnt2;
                pData3->m1 = 11;
                pData3->m4 = handle->mDma.size;
                CMS_RPC_IOP(0x30000, pData3, 16, rpc_i4);
                Cms_PushSendData(pData3);
            }
            if (handle->m108 > 0) {
                handle->m108 = -1;
                ret = Cms_SearchSect(handle, (handle->m20 >> 11) - handle->mF8);
                if (ret != 0) {
                    ret = Cms_ReadSect(handle, ret);
                }
                handle->m100 = ret << 11;
            } else if (handle->m108 < 0) {
                if (Cms_ReqStatus(handle->m4) == 0) {
                    handle->m104 += (unsigned int)handle->m100;
                    handle->m100 = 0;
                    Cms_ReleaseLoadHandle(&handle->m4, handle->m4);
                    handle->m108 = 0;
                    handle->mEC = handle->mE8;
                }
            } else if (handle->mFlag & 0x40) {
                handle->mC = 7;
                handle->mD = 0;
            }
            break;
        case 7:
            if (handle->mD == 0) {
                handle->mD++;
                if (handle->m4 != 0) {
                    handle->m4->m2 |= 0x80;
                }
                pData4 = Cms_PulSendData();
                pData4->m0 = cnt2;
                pData4->m1 = 6;
                pData4->m4 = -1;
                CMS_RPC_IOP(0x30000, pData4, 16, rpc_i5);
                Cms_PushSendData(pData4);
                break;
            }
            if (Cms_ReqStatus(handle->m4)) {
                handle->mA = 0;
                handle->mC = 0;
                handle->mD = 0;
                handle->mFlag = 0;
            }
            break;
        case 9:
            if (DAT_005248c0[cnt2].mState == 2) {
            stop:
                handle->mA = 0;
                handle->mC = 0;
                handle->mD = 0;
                handle->mFlag = 0;
                pData5 = Cms_PulSendData();
                pData5->m0 = cnt2;
                pData5->m1 = 6;
                pData5->m4 = -1;
                CMS_RPC_IOP(0x30000, pData5, 16, rpc_i6);
                Cms_PushSendData(pData5);
            }
            break;
        }
    }
    CmsStrLoadQueMain();
    DAT_00524667 = 0;
}

#endif
