#include "offsets.h"
#include <stdint.h>
#include <sys/sysctl.h>

extern uint64_t gKernelBase, gKernelSlide;

// You can obtain offsets from macOS KDK that matching xnu version;
// ref: /Library/Developer/KDKs/KDK_27.2.1_26B131.kdk/System/Library/Kernels/kernel.release.t8142
uint32_t off_proc_p_pid;
uint32_t off_proc_p_list_le_prev;
uint32_t off_proc_p_proc_ro;
uint32_t off_proc_ro_pr_task;
uint32_t off_proc_p_proc_ro;
uint32_t off_proc_p_fd;
uint32_t off_task_map;
uint32_t off_task_itk_space;
uint32_t off_ipc_space_is_table;
uint32_t off_ipc_entry_ie_object;
uint32_t off_ipc_port_ip_kobject;
uint32_t off_socket_so_rcv;
uint32_t off_sockbuf_sb_flags;
uint32_t off_sockbuf_sb_mbtail;
uint32_t off_fileproc_fp_glob;
uint32_t off_fileglob_fg_data;
uint32_t off_filedesc_fd_ofiles;
uint32_t off_vm_map_pmap;
uint32_t off_pmap_ttep;

uint32_t sizeof_ipc_entry;

uint64_t *symbols = NULL;

uint64_t ksymbols_t8142_25b131[] = {
    (0xFFFFFE0007FA5738),   // KSYMBOL_KERNPROC
    (0xFFFFFE000BCDDF00),   // KSYMBOL_IPC_ENTRY_LOOKUP
    (0xFFFFFE00093F0380),   // KSYMBOL_BTI_STR_X1_X0_RET
    (0xFFFFFE0009635B9C),   // KSYMBOL_BTI_STR_W1_X0_RET
    (0xFFFFFE000BD53B10),   // KSYMBOL_KALLOC_EXTERNAL
    (0xFFFFFE000BCBDEBC),   // KSYMBOL_COPYIN_MTE_LOAD_TAG (__copyin_mte_load_tag)
    (0xFFFFFE0007FA5C10),   // KSYMBOL_LIBSPTM_PAPT_RANGES
    (0xFFFFFE0007FA5C08),   // KSYMBOL_LIBSPTM_N_PAPT_RANGES
    (0xFFFFFE0007E84DE8),   // KSYMBOL_cpuTTEP
};

uint64_t ksym(enum ksymbol sym)
{
    return symbols[sym] + gKernelSlide - 0x8000;
};

void offsets_init(void) {
    off_proc_p_pid = 0x60;
    off_proc_p_list_le_prev = 0x8;
    off_proc_p_proc_ro = 0x18;
    off_proc_ro_pr_task = 0x8;
    off_proc_p_proc_ro = 0x18;
    off_proc_p_fd = 0xe0;
    off_task_map = 0x28;
    off_task_itk_space = 0x318;
    off_ipc_space_is_table = 0x48;
    off_ipc_entry_ie_object = 0x0;
    off_ipc_port_ip_kobject = 0x50;
    off_socket_so_rcv = 0x70;
    off_sockbuf_sb_flags = 0x80;
    off_sockbuf_sb_mbtail = 0x20;
    off_fileproc_fp_glob = 0x10;
    off_fileglob_fg_data = 0x38;
    off_filedesc_fd_ofiles = 0x28;
    off_vm_map_pmap = 0x58;
    off_pmap_ttep = 0x8;

    sizeof_ipc_entry = 0x18;

    symbols = ksymbols_t8142_25b131;
}