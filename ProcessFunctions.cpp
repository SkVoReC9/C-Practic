//
// Created by Александр on 04.10.2025.
//
#include <iostream>
#include <algorithm>
#include <string>
#include <vector>
#include <sys/types.h>
#include <sys/sysctl.h>
#include <libproc.h>
#include <mach/mach.h>
#include <mach/mach_vm.h>
#include <sys/user.h>
#include <pwd.h>
#include <unistd.h>      // fork(), setsid(), chdir(), close()
#include <stdlib.h>
#include <sys/stat.h>    // umask()
#include <fcntl.h>
#include <syslog.h>
// open(), O_RDWR
#include "ProcessFunctions.h"

#include <signal.h>
#ifndef VM_REGION_RECURSE_INFO_COUNT
#define VM_REGION_RECURSE_INFO_COUNT (sizeof(vm_region_recurse_info_t) / sizeof(natural_t))
#endif


const kinfo_proc *update_process_list(size_t &proc_count) {
    int mlb[3];
    size_t size = 0;
    mlb[0] = CTL_KERN;
    mlb[1] = KERN_PROC;
    mlb[2] = KERN_PROC_ALL;
    if (sysctl(mlb,3,nullptr,&size,nullptr,0)<0) {
        perror("sysctl");
        return nullptr;
    }

    std::cout << "size of process= " << size << "\n";

    auto size_of_process = size / sizeof(kinfo_proc);
    auto* arr_proc = new kinfo_proc[size_of_process];

    std::cout << "array memory address: " << arr_proc << "\n";

    if (sysctl(mlb,3,arr_proc,&size,nullptr,0)<0) {
        perror("sysctl");
        delete[] arr_proc;
        return nullptr;
    }
    proc_count = size_of_process;

    return arr_proc;
}

void printProcessInfo(const kinfo_proc &proc) {
    std::cout<<"============================================="<<std::endl;
    std::cout<<"Имя процесса "<< proc.kp_proc.p_comm<<std::endl;
    std::cout<<"PID процесса "<<" = "<<proc.kp_proc.p_pid<<std::endl;
    std::cout<<"UID процесса "<<proc.kp_eproc.e_ucred.cr_uid<<std::endl;
    passwd *pwd = getpwuid(proc.kp_eproc.e_ucred.cr_uid);
    if (pwd == nullptr) {
        std::cerr<<"PWD is null!";
    }else {
        std::cout<<"PWD is "<<pwd->pw_name<<std::endl;
    }
    std::cout<<"============================================="<<std::endl;
}

std::string filter_proc_by_uid(const kinfo_proc &proc) {
    return "";
}

const kinfo_proc *filter_proc_by_name(const std::string &name, const kinfo_proc* proc, const size_t size) {
    for (size_t i = 0; i < size; i++) {
       if (name == proc[i].kp_proc.p_comm) {
           std::cout<<"Process found with name "<<name<<std::endl;
           return &proc[i];
       }
    }
    std::cout<<"Process not found with name "<<name<<std::endl;
    return nullptr;

}

const kinfo_proc *filter_proc_by_pid(pid_t pid, const kinfo_proc *proc, const size_t size) {
    for (size_t i = 0; i < size; i++) {
        if (pid == proc[i].kp_proc.p_pid) {
            std::cout<<"Process found with pid "<<pid<<std::endl;
            return &proc[i];
        }
    }
    std::cout<<"Process not found with name "<<pid<<std::endl;
    return nullptr;
}

std::vector<kinfo_proc> filter_proc_by_user_owner(const std::string &user, const kinfo_proc *proc, const size_t size) {
    std::vector<kinfo_proc> user_process;
    passwd *pwd;
    int counter = 0;
    for (size_t i = 0; i < size; i++) {
         pwd = getpwuid(proc[i].kp_eproc.e_ucred.cr_uid);
        if (pwd->pw_name == user) {
            user_process.push_back(proc[i]);
        }
        counter++;
    }
    std::cout<<"Found with user owner "<<user<< " in "<<counter<<" process"<<std::endl;
    return user_process;
}


std::vector<MemoryRegionData> get_process_memory_regions(const kinfo_proc &proc) {
    std::vector<MemoryRegionData> regions;
    task_t task;

    if (kern_return_t kr_task = task_for_pid(mach_task_self(), proc.kp_proc.p_pid, &task); kr_task != KERN_SUCCESS) {
        std::cerr << "Ошибка task_for_pid для pid " << proc.kp_proc.p_pid
                  << ": " << mach_error_string(kr_task) << std::endl;
        return regions;
    }

    mach_vm_address_t address = 0;
    mach_vm_size_t size = 0;

    while (true) {
        vm_region_basic_info_data_t info;
        mach_msg_type_number_t infoCount = VM_REGION_BASIC_INFO_COUNT_64;
        mach_port_t object_name;

        // Получаем информацию о регионе памяти
        kern_return_t kr = mach_vm_region(
            task,
            &address,
            &size,
            VM_REGION_BASIC_INFO,
            reinterpret_cast<vm_region_info_t>(&info),
            &infoCount,
            &object_name
        );

        if (kr != KERN_SUCCESS) {
            break;
        }

        std::cout << "Найден регион: адрес=" << reinterpret_cast<void *>(address)
                  << ", размер=" << size
                  << ", защита=" << info.protection << std::endl;

        if ((info.protection & VM_PROT_READ) && size > 0) {
            std::cout<<"Записываем данные памяти"<<std::endl;
            std::vector<uint8_t> buffer(size);
            mach_vm_size_t bytes_read = 0;

            kr = mach_vm_read_overwrite(task, address, size,
                                      reinterpret_cast<mach_vm_address_t>(buffer.data()), &bytes_read);

            if (kr == KERN_SUCCESS) {
                MemoryRegionData region;
                region.start_address = address;
                region.size = bytes_read;
                region.content = std::move(buffer);
                regions.push_back(std::move(region));
            } else {
                std::cerr << "Ошибка чтения памяти по адресу " << reinterpret_cast<void *>(address)
                          << ": " << mach_error_string(kr) << std::endl;
            }
        }

        if (size > 0) {
            address += size;
        } else {
            address += 0x1000;
            std::cout << "Размер региона 0, увеличиваем адрес на 0x1000" << std::endl;
        }

        size = 0;

        static int iteration_count = 0;
        if (iteration_count++ > 1000) {
            std::cerr << "Превышено максимальное количество итераций" << std::endl;
            break;
        }
    }

    mach_port_deallocate(mach_task_self(), task);
    return regions;
}

void search_in_regions(const std::vector<MemoryRegionData>& regions) {
    int32_t target_int32 = 123456789;
    int64_t target_int64 = 123456789;

    std::vector<uint8_t> target_bytes_le(sizeof(target_int32));
    memcpy(target_bytes_le.data(), &target_int32, sizeof(target_int32));

    std::vector<uint8_t> target_bytes_be(sizeof(target_int32));
    const uint8_t* le_ptr = target_bytes_le.data();
    std::reverse_copy(le_ptr, le_ptr + sizeof(target_int32), target_bytes_be.begin());

    std::string target_string = "HELLO_WORLD_IN_PYTHON";

    for (const auto& region : regions) {
        const std::vector<uint8_t>& content = region.content;

        auto str_pos = std::search(content.begin(), content.end(),
                                target_string.begin(), target_string.end());
        if (str_pos != content.end()) {
            const size_t offset = str_pos - content.begin();
            std::cout << "Найдена строка по адресу: 0x"
                      << std::hex << (region.start_address + offset) << std::endl;
        }
    }
}
//Обработка сигналов
void signal_handler(int sig) {
    if (sig == SIGHUP) {
        need_update = 1;
    }else if (sig == SIGTERM) {
        sigint_status = 1;
    }
}
//Инициализируем обработчик сигналов
void setup_handler() {
    struct sigaction action;
    action.sa_handler = signal_handler;
    sigemptyset(&action.sa_mask);
    action.sa_flags = 0;

    sigaction(SIGHUP, &action, NULL);
    sigaction(SIGTERM, &action, NULL);
}
//Создаем демона для дальнейшей работы с обработкой сигналов с прерыванием
void create_daemon_process() {

    setprogname("my_daemon");
    std::cout<<"Инициализируем setup_handler для обработки сигналов демона"<<std::endl;
    setup_handler();

    pid_t pid_of_proc = fork();
    if (pid_of_proc > 0) {
        std::cout << "Демон запущен с PID: " << pid_of_proc << std::endl;
        exit(0);
    }

    openlog("my_daemon", LOG_PID, LOG_DAEMON);
    syslog(LOG_INFO, "Демон начинает работу");

    setsid();

    umask(0);

    chdir("/");

    close(STDIN_FILENO);
    close(STDOUT_FILENO);
    close(STDERR_FILENO);

    open("/dev/null", O_RDWR);
    open("/dev/null", O_WRONLY);
    open("/dev/null", O_RDONLY);

    syslog(LOG_INFO, "Демон перешёл в фоновый режим");

    while (!sigint_status) {
        if (need_update) {
            need_update = 0;
            syslog(LOG_INFO, "Демон %d получил статус SIGHUP", getpid());
        }
        syslog(LOG_INFO, "Демон в работе c PID: %d", getpid());
        for (auto i = 0; i<60 && !sigint_status; i++) {
            sleep(1);
        }
    }
    syslog(LOG_WARNING,"Демон был уничтожен!");
}