//
// Created by Александр on 04.10.2025.
//

#ifndef UNTITLED_PROCESSFUNCTIONS_H
#define UNTITLED_PROCESSFUNCTIONS_H

struct MemoryRegionData {
    mach_vm_address_t start_address;
    mach_vm_size_t size;
    std::vector<uint8_t> content; // содержимое региона
};

inline volatile sig_atomic_t sigint_status = 0;
inline volatile sig_atomic_t need_update = 0;
const kinfo_proc * update_process_list(unsigned long& some_param);
void printProcessInfo(const kinfo_proc& proc);
const kinfo_proc *filter_proc_by_name(const std::string& name, const kinfo_proc* proc, unsigned long count);
std::vector<kinfo_proc> filter_proc_by_user_owner(const std::string &user, const kinfo_proc *proc, unsigned long count);
std::string filter_proc_by_uid(const kinfo_proc& proc);
const kinfo_proc *filter_proc_by_pid(int pid, const kinfo_proc* proc, unsigned long count);
std::vector<MemoryRegionData> get_process_memory_regions(const kinfo_proc& proc);
void search_in_regions(const std::vector<MemoryRegionData>& regions);
void create_daemon_process();
void signal_handler(int sig);
void setup_handler();

#endif //UNTITLED_PROCESSFUNCTIONS_H