#define M_EXT           0x0001  /* has associated external storage */

#define MT_DATA         1       /* dynamic (data) allocation */

//ref: https://xnu.h4ck.kr/27.2.1_26B131/kernel.release.t8142/struct/ext_ref.html
//0x18 bytes (sizeof)
struct ext_ref
{
    struct mbuf *paired;                //0x0
    u_int16_t minref;                   //0x8
    u_int16_t refcnt;                   //0xa
    u_int16_t prefcnt;                  //0xc
    u_int16_t flags;                    //0xe
    u_int32_t priv;                     //0x10
};
_Static_assert(sizeof(struct ext_ref) == 0x18, "mismatch sizeof(struct ext_ref)");

//ref: https://xnu.h4ck.kr/27.2.1_26B131/kernel.release.t8142/struct/m_ext.html
//0x28 bytes (sizeof)
struct m_ext
{
    char* ext_buf;                                  //0x0
    uint64_t ext_free;                              //0x8
    uint32_t ext_size;                              //0x10
    char *ext_arg;                                  //0x18
    struct ext_ref *ext_refflags;                   //0x20
};
_Static_assert(sizeof(struct m_ext) == 0x28, "mismatch sizeof(struct m_ext)");


//ref: https://xnu.h4ck.kr/27.2.1_26B131/kernel.release.t8142/struct/m_hdr.html
//0x20 bytes (sizeof)
struct m_hdr
{
    struct mbuf *mh_next;               //0x0
    struct mbuf *mh_nextpkt;            //0x8
    uintptr_t mh_data;                  //0x10
    int32_t mh_len;                     //0x18
    u_int16_t mh_type;                  //0x1c
    u_int16_t mh_flags;                 //0x1e
};
_Static_assert(sizeof(struct m_hdr) == 0x20, "mismatch sizeof(struct m_hdr)");


//ref: https://xnu.h4ck.kr/27.2.1_26B131/kernel.release.t8142/struct/m_hdr_common.html
//0xe0 bytes (sizeof)
struct m_hdr_common
{
    struct m_hdr M_hdr;                 //0x0
    struct m_ext M_ext;                 //0x20
    uint64_t m_hdr_crumbs;              //0x48
    char M_pkthdr[0x90];                //0x50
};
_Static_assert(sizeof(struct m_hdr_common) == 0xe0, "mismatch sizeof(struct m_hdr_common)");


//ref: https://xnu.h4ck.kr/27.2.1_26B131/kernel.release.t8142/struct/mbuf.html
//0x200 bytes (sizeof)
struct mbuf
{
    struct m_hdr_common M_hdr_common;   //0x0
    union
    {
        char MH_databuf[288];           //0xe0
        char M_databuf[288];            //0xe0
    } M_dat;                            //0xe0
};
_Static_assert(sizeof(struct mbuf) == 0x200, "mismatch sizeof(struct mbuf)");


#define m_len           M_hdr_common.M_hdr.mh_len
#define m_data          M_hdr_common.M_hdr.mh_data
#define m_type          M_hdr_common.M_hdr.mh_type
#define m_flags         M_hdr_common.M_hdr.mh_flags
#define m_ext           M_hdr_common.M_ext

//ref: https://xnu.h4ck.kr/27.2.1_26B131/kernel.release.t8142/struct/waitq.html
//0x28 bytes (sizeof)
struct waitq
{
    char opaque[40];                    //0x0
};
_Static_assert(sizeof(struct waitq) == 0x28, "mismatch sizeof(struct waitq)");


//ref: https://xnu.h4ck.kr/27.2.1_26B131/kernel.release.t8142/struct/selinfo.html
//0x38 bytes (sizeof)
struct selinfo
{
    union
    {
        struct waitq si_waitq;             //0x0
        uint8_t si_waitq_storage[40];      //0x0
    };                                     //0x0
    uint64_t si_note;                      //0x28
    uint32_t si_flags;                     //0x30
};
_Static_assert(sizeof(struct selinfo) == 0x38, "mismatch sizeof(struct selinfo)");


//ref: https://xnu.h4ck.kr/27.2.1_26B131/kernel.release.t8142/struct/sockbuf.html
//0xc0 bytes (sizeof)
struct sockbuf
{
    uint32_t sb_cc;                                   //0x0
    uint32_t sb_hiwat;                                //0x4
    uint32_t sb_mbcnt;                                //0x8
    uint32_t sb_mbmax;                                //0xc
    uint32_t sb_ctl;                                  //0x10
    uint32_t sb_lowat;                                //0x14
    struct mbuf *sb_mb;                               //0x18
    struct mbuf *sb_mbtail;                           //0x20
    struct mbuf *sb_lastrecord;                       //0x28
    struct socket *sb_so;                             //0x30
    struct selinfo sb_sel;                            //0x38
    struct timeval sb_timeo;                          //0x70
    uint32_t sb_flags;                                //0x80
    uint32_t sb_idealsize;                            //0x84
    void (*sb_upcall)(struct socket *, void *, int);  //0x88
    void *sb_upcallarg;                               //0x90
    uint32_t sb_wantlock;                             //0x98
    uint32_t sb_waiters;                              //0x9c
    struct thread *sb_cfil_thread;                    //0xa0
    uint32_t sb_cfil_refs;                            //0xa8
    uint32_t sb_preconn_hiwat;                        //0xac
    struct mbuf *sb_sendhead;                         //0xb0
    int sb_sendoff;                                   //0xb8
};
_Static_assert(sizeof(struct sockbuf) == 0xc0, "mismatch sizeof(struct sockbuf)");

