#include "Thread.hpp"
#include <unistd.h>
#include <vector>
#include <ctime>
#include <signal.h>
#include <wait.h>

class Task
{
public:
    Task(int x, int y) : _x(x), _y(y)
    {
    }
    void Execute()
    {
        // signal(SIGCHLD, SIG_IGN);
        pid_t id = fork();
        if (id == 0)
        {
            execl("/usr/bin/ls", "ls", "-a", "-l", nullptr);
            exit(0);
        }

        sleep(1);
        wait(nullptr);
    }
    void Print()
    {
        std::cout << _x << " + " << _y << " = " << _result << std::endl;
    }

private:
    int _x;
    int _y;
    int _result;
    ///////....
};

int main()
{
    Task tk(10, 20);
    ThreadModule::Thread t([&tk]() -> void
                           { tk.Execute(); });

    t.Start();

    t.Join();

    tk.Print();
    return 0;
}