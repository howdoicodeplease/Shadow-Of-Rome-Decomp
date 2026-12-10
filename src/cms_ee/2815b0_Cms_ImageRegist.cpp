// Recovered from cms_ee.cpp: Cms_ImageRegist at 0x2815b0, 384 bytes.
// small thread clean C

#ifndef RECOVERED_CMS_IMAGEREGIST_CPP
#define RECOVERED_CMS_IMAGEREGIST_CPP

// classCMS_EE::Cms_ImageRegist  0x2815b0  (384 bytes)  from cms_ee.c
// Registers a data image for a bank: keeps its info table and file path,
// builds the image path for the current media (";1" suffixed and located
// on disc for CD/DVD, "host0:" prefixed for host media) and stores it.

struct sceCdlFILE {
    unsigned int lsn;
    unsigned int size;
    char name[16];
    unsigned char date[8];
    unsigned int flag;
};

class classCMS_EE {
public:
    sceCdlFILE mImage_file[16];     // +0x0
    char **mFile_path[16];           // +0x240
    unsigned int *mInfo_tbl[16];    // +0x280
    char mImage_path[16][64];       // +0x2c0
    void Cms_ImageRegist(unsigned char bank, char *image_path, unsigned int *info_tbl, char **file_path);
};

extern unsigned char DAT_00524660;
extern char DAT_00526990[];

extern "C" char *strcpy(char *, const char *);
extern "C" char *strcat(char *, const char *);
extern "C" int sceCdSearchFile(sceCdlFILE *fp, const char *name);

void classCMS_EE::Cms_ImageRegist(unsigned char bank, char *image_path, unsigned int *info_tbl, char **file_path)
{
    unsigned char media;

    media = DAT_00524660;
    mInfo_tbl[bank] = info_tbl;
    mFile_path[bank] = file_path;
    if (media == 0 || media == 1) {
        strcpy(DAT_00526990, image_path);
        strcat(DAT_00526990, ";1");
        strcpy(mImage_path[bank], DAT_00526990);
        while (!sceCdSearchFile(&mImage_file[bank], DAT_00526990))
            ;
    } else if (media == 2) {
        strcpy(DAT_00526990, "host0:");
        strcat(DAT_00526990, image_path);
        strcpy(mImage_path[bank], DAT_00526990);
    } else if (media == 3) {
        strcpy(DAT_00526990, "host0:");
        strcat(DAT_00526990, image_path);
        strcat(DAT_00526990, "\\");
        strcpy(mImage_path[bank], DAT_00526990);
    }
}

#endif
