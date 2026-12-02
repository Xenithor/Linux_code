#include "Thread.hpp"
#include <unistd.h>
#include <vector>

class ThreadData
{
public:
    ThreadData(int x, int y) : _x(x), _y(y)
    {
    }

public:
    int _x;
    int _y;
    int _z;
    double _d;
    int _result;
};

void Loop(ThreadData &td)
{
    char name[64];
    pthread_getname_np(pthread_self(), name, sizeof(name));
    std::cout << td._x << " , " << td._y << std::endl;
    std::cout << td._z << " , " << td._d << std::endl;

    sleep(1);
    // int cnt = 5;
    // while (cnt > 0)
    // {
    //     std::cout << "new thread running: " << name << " cnt : " << cnt-- << std::endl;
    //     sleep(1);
    // }
}
int main()
{
    ThreadData td(1, 2);
    std::vector<ThreadModule::Thread<ThreadData>> threads;
    const int num = 10;
    for (int i = 0; i < 10; i++)
    {
        threads.emplace_back(Loop, td);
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