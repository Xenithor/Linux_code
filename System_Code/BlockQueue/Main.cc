#include "BlockQueue.hpp"
#include <unistd.h>

int num = 1;
pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

int GetNumber()
{
    pthread_mutex_lock(&lock);
    int number = num++;
    pthread_mutex_unlock(&lock);
    return number;
}

void *ConsumerRoutine(void *args)
{
    int nunmber = GetNumber();
    std::string name = "Consumer-" + std::to_string(nunmber);
    pthread_setname_np(pthread_self(), name.c_str());

    BlockQueue<int> *bq = static_cast<BlockQueue<int> *>(args);
    while (true)
    {
        sleep(5);

        int data;
        bq->Pop(&data);
        std::cout << name << " 消费: " << data << std::endl;
    }
}

void *ProductorRouine(void *args)
{
    int nunmber = GetNumber();
    std::string name = "Productor-" + std::to_string(nunmber);
    pthread_setname_np(pthread_self(), name.c_str());

    BlockQueue<int> *bq = static_cast<BlockQueue<int> *>(args);
    int data = 10;
    while (true)
    {
        bq->Enqueue(data);
        std::cout << name << " 生产: " << data++ << std::endl;
    }
}

int main()
{
    BlockQueue<int> *bq = new BlockQueue<int>();
    pthread_t c, p;
    pthread_create(&c, nullptr, ConsumerRoutine, bq);
    pthread_create(&p, nullptr, ProductorRouine, bq);
    pthread_join(c, nullptr);
    pthread_join(p, nullptr);

    return 0;
}