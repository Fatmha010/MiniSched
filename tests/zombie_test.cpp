#include <iostream>
#include <unistd.h>
#include <sys/wait.h>

using namespace std;

int main()
{
    pid_t pid = fork();

    if (pid < 0)
    {
        cout << "Fork failed!" << endl;
        return 1;
    }

    if (pid == 0)
    {
        cout << "Child process is running." << endl;
        return 0;
    }
    else
    {
        int status;

        cout << "Parent is waiting for child..." << endl;

        waitpid(pid, &status, 0);

        cout << "Child process finished." << endl;
        cout << "Zombie process prevented successfully!" << endl;
    }

    return 0;
}
