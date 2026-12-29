#include <stdio.h>
#include <stdint.h>

#define VM_KERNEL_LINK_ADDR 0xFFFFFE0007004000ULL

extern uint32_t off_proc_p_pid;
extern uint32_t off_proc_p_list_le_prev;
extern uint32_t off_proc_p_proc_ro;
extern uint32_t off_proc_ro_pr_task;
extern uint32_t off_proc_p_proc_ro;
extern uint32_t off_proc_p_fd;
extern uint32_t off_task_map;
extern uint32_t off_task_itk_space;
extern uint32_t off_ipc_space_is_table;
extern uint32_t off_ipc_entry_ie_object;
extern uint32_t off_ipc_port_ip_kobject;
extern uint32_t off_socket_so_rcv;
extern uint32_t off_sockbuf_sb_flags;
extern uint32_t off_sockbuf_sb_mbtail;
extern uint32_t off_fileproc_fp_glob;
extern uint32_t off_fileglob_fg_data;
extern uint32_t off_filedesc_fd_ofiles;
extern uint32_t off_vm_map_pmap;
extern uint32_t off_pmap_ttep;

extern uint32_t sizeof_ipc_entry;

enum ksymbol {
  KSYMBOL_KERNPROC,
  KSYMBOL_IPC_ENTRY_LOOKUP,
  KSYMBOL_STR_X1_X0_RET,
  KSYMBOL_STR_W1_X0_RET,
  KSYMBOL_KALLOC_EXTERNAL,
  KSYMBOL_COPYIN_MTE_LOAD_TAG,
  KSYMBOL_LIBSPTM_PAPT_RANGES,
  KSYMBOL_LIBSPTM_N_PAPT_RANGES,
  KSYMBOL_cpuTTEP,
};

uint64_t ksym(enum ksymbol sym);
void offsets_init(void);