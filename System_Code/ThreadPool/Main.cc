#include "Logger.hpp"
#include "ThreadPool.hpp"

#include <iostream>
#include <memory>
#include <functional>
#include <ctime>
#include <cstdlib>

using namespace NS_LOG_MODULE;
using namespace NS_THREAD_POOL_MODULE;

class Task
{
public:
    Task() {}
    Task(int x, int y) : _x(x), _y(y)
    {
    }
    void operator()()
    {
        _result = _x + _y;
    }
    std::string Result()
    {
        return std::to_string(_x) + "+" + std::to_string(_y) + "=" + std::to_string(_result);
    }
    ~Task() {}

private:
    int _x;
    int _y;
    int _result;
};

int main()
{
    ENABLE_CONSOLE_LOG_STRATEGY();
    srand((long)time(nullptr) ^ getpid());
    std::unique_ptr<ThreadPool<Task>> tp = std::make_unique<ThreadPool<Task>>();
    tp->Start();

    int cnt = 10;
    while (cnt--)
    {
        int x = rand() % 10 + 1;
        usleep(137);
        int y = rand() % 20;
        Task t(x, y);
        tp->Enqueue(t);
        sleep(1);

        // tp->Enqueue([](){
        //         LOG(LogLevel::DEBUG) << "我是一个任务, 正在被处理...";
        //     }
        // );
        // sleep(1);
    }

    tp->Stop();
    tp->Wait();

    return 0;
}