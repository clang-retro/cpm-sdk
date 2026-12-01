/* <cpm.h>: the BDOS names and data structures, bdos_es(), cpm_farcopy()
 * and bios(). */
#include <cpm.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

static int failures;

#define CHECK(c)                                                    \
    do {                                                            \
        if (!(c)) {                                                 \
            printf("FAIL line %d: %s\n", __LINE__, #c);             \
            failures++;                                             \
        }                                                           \
    } while (0)

#define PTR(p) ((unsigned)(uintptr_t)(p))

_Static_assert(sizeof(struct cpm_fcb) == 36, "FCB");
_Static_assert(sizeof(struct cpm_dir) == 32, "directory entry");
_Static_assert(sizeof(struct cpm_dpb) == 17, "DPB");
_Static_assert(sizeof(struct cpm_dat) == 4, "DAT");
_Static_assert(sizeof(struct cpm_scbpb) == 4, "SCBPB");
_Static_assert(sizeof(struct cpm_pfcb) == 4, "PFCB");
_Static_assert(sizeof(struct cpm_ccb) == 4, "CCB");
_Static_assert(sizeof(struct cpm_mcb) == 5, "MCB");
#ifdef __CPM86__
_Static_assert(sizeof(struct cpm_biosd) == 5, "BIOS descriptor");
#else
_Static_assert(sizeof(struct cpm_biospb) == 8, "BIOSPB");
#endif

/* Fill an FCB for a file on the default drive. */
static void
set_name(struct cpm_fcb *f, const char *name, const char *type)
{
    memset(f, 0, sizeof(*f));
    memcpy(f->name, name, 8);
    memcpy(f->type, type, 3);
}

/* Write two records with Write Sequential, read them back with Read
 * Sequential and Read Random, find the file with Search for First and
 * delete it. */
static void
test_files(void)
{
    static uint8_t buf[2][CPM_RECORD];
    struct cpm_fcb f;

    set_name(&f, "SEQTEST ", "DAT");
    bdos(BDOS_DELETE, PTR(&f));
    set_name(&f, "SEQTEST ", "DAT");
    CHECK((uint8_t)bdos(BDOS_MAKE, PTR(&f)) != 0xff);
    for (int r = 0; r < 2; r++) {
        memset(buf[r], 'a' + r, CPM_RECORD);
        bdos(BDOS_SET_DMA, PTR(buf[r]));
        CHECK((uint8_t)bdos(BDOS_WRITE_SEQ, PTR(&f)) == 0);
    }
    CHECK((uint8_t)bdos(BDOS_CLOSE, PTR(&f)) != 0xff);

    set_name(&f, "SEQTEST ", "DAT");
    CHECK((uint8_t)bdos(BDOS_OPEN, PTR(&f)) != 0xff);
    memset(buf, 0, sizeof(buf));
    for (int r = 0; r < 2; r++) {
        bdos(BDOS_SET_DMA, PTR(buf[r]));
        CHECK((uint8_t)bdos(BDOS_READ_SEQ, PTR(&f)) == 0);
        CHECK(buf[r][0] == 'a' + r && buf[r][CPM_RECORD - 1] == 'a' + r);
    }
    /* Set Random Record gives the next record: 2. */
    bdos(BDOS_SET_RANDOM, PTR(&f));
    CHECK(f.r[0] == 2 && f.r[1] == 0 && f.r[2] == 0);
    f.r[0] = 1;
    bdos(BDOS_SET_DMA, PTR(buf[0]));
    CHECK((uint8_t)bdos(BDOS_READ_RANDOM, PTR(&f)) == 0);
    CHECK(buf[0][0] == 'b');
    bdos(BDOS_CLOSE, PTR(&f));

    static uint8_t dma[CPM_RECORD];
    set_name(&f, "SEQTEST ", "DA?");
    bdos(BDOS_SET_DMA, PTR(dma));
    unsigned i = (uint8_t)bdos(BDOS_SEARCH_FIRST, PTR(&f));
    CHECK(i < 4);
    if (i < 4) {
        struct cpm_dir *d = (struct cpm_dir *)dma + i;
        CHECK(memcmp(d->name, "SEQTEST DAT", 11) == 0);
    }

    set_name(&f, "SEQTEST ", "DAT");
    CHECK((uint8_t)bdos(BDOS_DELETE, PTR(&f)) != 0xff);
    set_name(&f, "SEQTEST ", "DAT");
    CHECK((uint8_t)bdos(BDOS_OPEN, PTR(&f)) == 0xff);
    bdos(BDOS_SET_DMA, CPM_BUFF);
}

/* Read the disk parameter block of the current disk with bdos_es() and
 * cpm_farcopy(). */
static void
test_dpb(void)
{
    struct cpm_dpb dpb;
    uint32_t a = bdos_es(BDOS_DPB_ADDR, 0);
    CHECK(CPM_OFF(a) != 0);
    cpm_farcopy(&dpb, a, 15);
    CHECK(dpb.spt != 0);
    CHECK(dpb.blm == (1u << dpb.bsh) - 1);
    CHECK(dpb.drm != 0 && dpb.dsm != 0);
}

/* Write characters with the BIOS and the BDOS console functions. */
static void
test_console(void)
{
    bios(BIOS_CONOUT, 'b', 0);
    bios(BIOS_CONOUT, 'i', 0);
    bios(BIOS_CONOUT, 'o', 0);
    bios(BIOS_CONOUT, 's', 0);
    bios(BIOS_CONOUT, '\r', 0);
    bios(BIOS_CONOUT, '\n', 0);
    /* The console status is 0 (no key) or FFh (a key is waiting). */
    unsigned st = (uint8_t)bios(BIOS_CONST, 0, 0);
    CHECK(st == 0 || st == 0xff);
    st = (uint8_t)bdos(BDOS_CONST, 0);
    CHECK(st == 0 || st == 0xff);
    bdos(BDOS_PRINT, PTR("print$"));
    bdos(BDOS_CONOUT, '\r');
    bdos(BDOS_CONOUT, '\n');
}

int
main(void)
{
    test_console();
    test_files();
    test_dpb();
#ifdef __CPM86__
    /* The DMA address is in the data group. */
    static uint8_t dma[CPM_RECORD];
    bdos(BDOS_SET_DMA, PTR(dma));
    uint32_t d = bdos_es(BDOS_GET_DMA, 0);
    CHECK(CPM_OFF(d) == PTR(dma));
    bdos(BDOS_SET_DMA, CPM_BUFF);
#endif
    printf("%s\n", failures ? "failed" : "ok");
    return failures != 0;
}
