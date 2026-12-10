// Recovered declaration for classWORK_CORE, from the legacy DWARF 1 records
// in SLES_529.50 (SHA-256 7d6133258ae1c5bc16ea5db98b8860045da34fcbefc5211648ad8c56525d9f10).
//
// Evidence (decomp/tools/type_layout.py, record 0x1259466):
//   classWORK_CORE     recorded size 64, no base classes, 28 members
//   mBe_flag           0    unsigned char      mWork_status  6    unsigned short
//   mGroup             1    unsigned char      mRes_group    8    unsigned char
//   mId                2    unsigned char      mRes_id       9    unsigned char
//   mType              3    unsigned char      mRes_type    10    unsigned char
//   mKind              4    unsigned char      mRes_kind    11    unsigned char
//   mSet_no            5    unsigned char      mWork_unq_id 12    signed integer
//   mCtrl_type        16    unsigned char      mSub_type    17    unsigned char
//   mSet_file_type    18    signed char        work_core_reserved 19 unsigned char[1]
//   mRno0             20    unsigned char      mRno1        21    unsigned char
//   mRno2             22    unsigned char      mRno3        23    unsigned char
//   mFree0..mFree3    24..27 unsigned char
//   mCondition        32    unsigned long      mCondition_old 40  unsigned long
//   mCondition2       48    unsigned long      mCondition2_old 56 unsigned long
//
// The four condition fields are eight bytes apart because unsigned long is
// eight bytes on this target (measured with mwccps2 3.0: char 1, short 2,
// int 4, long 8, long long 8, float 4, double 8, pointer 4, bool 1, enum 4),
// which is what makes the 64-byte recorded size fall out of the layout.

class classWORK_CORE {
public:
    unsigned char mBe_flag;
    unsigned char mGroup;
    unsigned char mId;
    unsigned char mType;
    unsigned char mKind;
    unsigned char mSet_no;
    unsigned short mWork_status;
    unsigned char mRes_group;
    unsigned char mRes_id;
    unsigned char mRes_type;
    unsigned char mRes_kind;
    int mWork_unq_id;
    unsigned char mCtrl_type;
    unsigned char mSub_type;
    signed char mSet_file_type;
    unsigned char work_core_reserved[1];
    unsigned char mRno0;
    unsigned char mRno1;
    unsigned char mRno2;
    unsigned char mRno3;
    unsigned char mFree0;
    unsigned char mFree1;
    unsigned char mFree2;
    unsigned char mFree3;
    unsigned long mCondition;
    unsigned long mCondition_old;
    unsigned long mCondition2;
    unsigned long mCondition2_old;
};
