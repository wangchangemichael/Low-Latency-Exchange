#pragma once

#include <thread>
#include <sys/syscall.h>
#include <unistd.h>
#include <iostream>
#include <atomic>

namespace Common
{
    inline auto setThreadCore(int core_id) noexcept
    {
        cpu_set_t cpu_set;
        CPU_ZERO(&cpu_set);
        CPU_SET(core_id, &cpu_set);
        return (pthread_setaffinity_np(pthread_self(), sizeof(cpu_set_t), &cpu_set) == 0);
    }

    template <typename T, typename... A>
    inline auto createAndStartThread(int core_id, const std::string& name, T&& func, A&& ... args) noexcept
    {
        auto new_thread = new std::thread([&](){
            if (core_id >= 0 && !setThreadCore(core_id))
            {
                std::cerr << "Failed setting affinity of Thread: " << name << " to cpu: " << core_id << std::endl;
                exit(EXIT_FAILURE);
            }
            std::cerr << "Succeeded setting affinity of Thread: " << name << " to cpu: " << core_id << std::endl;
            std::forward<T>(func)(std::forward<A>(args)...);
        });

        using namespace std::literals::chrono_literals; 
        std::this_thread::sleep_for(1s);
        
        return new_thread;
    }


}


