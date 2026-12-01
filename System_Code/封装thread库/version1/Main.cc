#include "Thread.hpp"
#include <unistd.h>
#include <vector>

void Loop()
{
    char name[64];
    pthread_getname_np(pthread_self(), name, sizeof(name));
    int cnt = 5;
    while (cnt > 0)
    {
        std::cout << "new thread running: " << name << " cnt : " << cnt-- << std::endl;
        sleep(1);
    }
}
int main()
{
    std::vector<ThreadModule::Thread> threads;
    const int num = 10;
    for (int i = 0; i < 10; i++)
    {
        threads.emplace_back(Loop);
    }

    for (auto &t : threads)
    {
        t.Start();
    }

    // for (auto &t : threads)
    // {
    //     t.Die();
    // }

    for (auto &t : threads)
    {
        t.Join();
        t.PrintInfo();
    }
    return 0;
}