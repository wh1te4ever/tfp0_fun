#include "kextrw.h"
#include "offsets.h"
#include <unistd.h>
#include <assert.h>

// Tuned smr_base and t1sz_boot for Mac17,3 / macOS 27.2.1;
uint64_t kread_smrptr(uint64_t va)
{
    uint64_t value = kextrw_kreadptr(va);

    uint64_t smr_base = 2;
    uint64_t t1sz_boot = 0x11;

    uint64_t bits = (smr_base << (62-t1sz_boot));   // (2 << 62-0x11) = 0x400000000000
    
    if((value & bits) == 0) {
        return ((value & (0xFFFFFFFFFFFFC000LL & ~bits)) | bits);
    }
    return (value & 0xFFFFFFFFFFFFFFE0);
}

uint64_t proc_find(pid_t pid) {
    uint64_t proc = kextrw_kread64(ksym(KSYMBOL_KERNPROC));  

    while (1) {
        if(kextrw_kread32(proc + off_proc_p_pid) == pid) {
            return proc;
        }
        proc = kextrw_kread64(proc + off_proc_p_list_le_prev);
        if(!proc) {
            break;
        }
    }
    
    return -1;
}

uint64_t proc_task(uint64_t proc)
{
    uint64_t p_proc_ro = kextrw_kread64(proc + off_proc_p_proc_ro);
    uint64_t pr_task = kextrw_kread64(p_proc_ro + off_proc_ro_pr_task);
    return pr_task;
}

uint64_t proc_self(void) {
    return proc_find(getpid());
}

uint64_t task_self(void) {
    uint64_t selfProc = proc_find(getpid());
    uint64_t selfTask = proc_task(selfProc);
    return selfTask;
}

uint64_t ipc_entry_lookup(uint64_t task, mach_port_t port)
{
    uint64_t itk_space = kextrw_kreadptr(task + off_task_itk_space);
    uint64_t is_table = kread_smrptr(itk_space + off_ipc_space_is_table);
    uint64_t ipc_entry = (is_table + (sizeof_ipc_entry * (port >> 8)));
    return ipc_entry;
}

uint64_t task_get_ipc_port_kobject(uint64_t task, mach_port_t port)
{
    uint64_t ipc_entry = ipc_entry_lookup(task, port);
    uint64_t object = kextrw_kreadptr(ipc_entry + off_ipc_entry_ie_object);
    uint64_t kobject = kextrw_kreadptr(object + off_ipc_port_ip_kobject);
    return kobject;
}

uint64_t fg_get_data(uint64_t fg)
{
    return kextrw_kreadptr(fg + off_fileglob_fg_data);
}

uint64_t fp_get_data(uint64_t fp)
{
    uint64_t fg = kextrw_kreadptr(fp + off_fileproc_fp_glob);
    return fg_get_data(fg);
}

uint64_t vm_map_self(void) {
    return kextrw_kreadptr(task_self() + off_task_map);
}

uint64_t pmap_self(void)
{
    return kextrw_kreadptr(vm_map_self() + off_vm_map_pmap);
}

uint64_t ttep_self(void)
{
	return kextrw_kread64(pmap_self() + off_pmap_ttep);
}