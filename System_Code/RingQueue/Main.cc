#include "RingQueue.hpp"
#include "Task.hpp"
#include <unistd.h>
#include <ctime>
#include <cstdlib>

void *ProductorRoutine(void *args)
{
    RingQueue<Task> *rq = static_cast<RingQueue<Task> *>(args);

    while (true)
    {
        // 1. 获取数据 -- 花时间的！
        int x = rand() % 10 + 1;
        usleep(123);
        int y = rand() % 10 + 1;
        Task t(x, y);

        // 2. 生产数据
        rq->Enqueue(t);
        std::cout << "生成任务: " << t.Question() << std::endl;
    }
}

void *ConsumerRoutine(void *args)
{
    RingQueue<Task> *rq = static_cast<RingQueue<Task> *>(args);

    int data = 0;
    while (true)
    {
        sleep(1);
        // 1. 消费
        Task t;
        rq->Pop(&t);

        // 2. 处理任务
        t();

        std::cout << "消费并完成任务: " << t.getResult() << std::endl;
    }
}

int main()
{
    srand(time(nullptr) ^ getpid());
    RingQueue<Task> *rq = new RingQueue<Task>();
    pthread_t c, p;
    pthread_create(&p, nullptr, ProductorRoutine, rq);
    pthread_create(&c, nullptr, ConsumerRoutine, rq);
    pthread_join(c, nullptr);
    pthread_join(p, nullptr);

    return 0;
}