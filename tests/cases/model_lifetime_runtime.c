/* Observe both runtime release implementations using their respective model ABI. */
#include <stdlib.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <stddef.h>

enum { FIX_STR, FIX_STRING, FIX_ROWS, FIX_ROW, FIX_PACKED, KNOWN };
static void *known[KNOWN];
static int released[KNOWN], logv[64], count;

static int allocation_id(void *p) {
    if (!p) return 0;
    for (int i=0; i<KNOWN; i++) if (known[i]==p) return i+1;
    return -1;
}

static void observed_free(void *p) {
    int id=allocation_id(p);
    if (count < (int)(sizeof logv / sizeof *logv)) logv[count]=id;
    count++;
    if (id > 0 && !released[id-1]++) free(p);
}

#ifdef UNISA_CX_MODEL_LIFETIME
#include "model_decode_host.h"
typedef CxModel Model;
static void model_release(Model *m) { cxml_release(m, observed_free); }
#else
#define UNISA_PACKAGE_FREE observed_free
#define UNISA_PACKAGE_REALLOC realloc
#define UNISA_RUNTIME_LIBRARY
#include "../../archive/reference-c/exec/c/run.c"
#endif

int main(void) {
    Model m={0}, empty={0};
    m.ns=2; m.nstr=2; m.loaded=1;
    m.str=calloc((size_t)m.nstr,sizeof *m.str); known[FIX_STR]=m.str;
    m.rowk=calloc((size_t)m.ns,sizeof *m.rowk); known[FIX_ROWS]=m.rowk;
    if (!m.str || !m.rowk) return 2;
    m.str[0]=malloc(1); known[FIX_STRING]=m.str[0];
    m.rowk[1]=malloc(sizeof(int)); known[FIX_ROW]=m.rowk[1];
    if (!m.str[0] || !m.rowk[1]) return 2;
#ifdef UNISA_CX_MODEL_LIFETIME
    m.packed=malloc(1); known[FIX_PACKED]=m.packed;
    if (!m.packed) return 2;
#endif

    /* Fixture order is nested slots first, then owned model members in ABI
       order. The current ABI releases its packed storage ahead of the tables. */
    int expected[sizeof logv / sizeof *logv], n=0;
    for (int i=0; i<m.nstr; i++) expected[n++]=allocation_id(m.str[i]);
    for (int i=0; i<m.ns; i++) expected[n++]=allocation_id(m.rowk[i]);
    size_t end=sizeof m;
#ifdef UNISA_CX_MODEL_LIFETIME
    expected[n++]=allocation_id(m.packed);
    end=offsetof(Model,packed);
#endif
    for (size_t at=offsetof(Model,str); at<end; at+=sizeof(void *)) {
        void *pointer;
        memcpy(&pointer,(const unsigned char *)&m+at,sizeof pointer);
        if (n == (int)(sizeof expected / sizeof *expected)) return 2;
        expected[n++]=allocation_id(pointer);
    }
    model_release(&m);
    int matched=count<n ? count : n;
    printf("zero=%d calls=%d expected=%d ordered=%d\n",
           !memcmp(&m,&empty,sizeof m),count,n,!memcmp(logv,expected,(size_t)matched*sizeof *logv));
    return 0;
}
