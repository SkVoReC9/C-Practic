#include <iostream>
#include <string>
#include <vector>
#include <sys/sysctl.h>
#include <mach/mach.h>
#include "ProcessFunctions.cpp"



int main() {
    const kinfo_proc* proc_arr = nullptr;
    const kinfo_proc* proc = nullptr;
    size_t proc_count = 0;
    proc_arr = update_process_list(proc_count);
    std::vector<MemoryRegionData> region_infos;

    std::cout<<system("id")<<std::endl;

    if (proc_arr!=nullptr) {
        proc = filter_proc_by_pid(8553,proc_arr,proc_count);
        region_infos = get_process_memory_regions(*proc);
    }
    if (!region_infos.empty()) {
        search_in_regions(region_infos);
    }

    std::string user_for_search;
    std::getline(std::cin, user_for_search);

    if (proc_arr!=nullptr) {
        const auto user_proc_owner = filter_proc_by_user_owner(user_for_search, proc_arr, proc_count);
        if (user_proc_owner.empty()) {
            std::cerr<<"Список процессов пользователя пустой"<<std::endl;
        }
        std::cout<<"Процессы принадлежащие user: "<<user_for_search<<std::endl;
        for (const auto & size : user_proc_owner) {
            std::cout<<"====================================="<<std::endl;
            std::cout<<size.kp_proc.p_comm<<std::endl;
            std::cout<<size.kp_proc.p_pid<<std::endl;
            std::cout<<size.kp_eproc.e_ucred.cr_uid<<std::endl;
        }
    }
    if (proc_arr!=nullptr) {
        for (auto i = 0; i < proc_count; i++) {
            printProcessInfo(proc_arr[i]);
        }
    }

    delete[] proc_arr;
    //Демон для дальнейшей обработки регионов памяти
    create_daemon_process();
    return 0;
}

