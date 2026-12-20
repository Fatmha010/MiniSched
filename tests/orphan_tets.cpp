#include <iostream>
#include <unistd.h>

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
        sleep(2);

        cout << "Child process is running." << endl;
        cout << "Child process completed." << endl;
    }
    else
    {
        cout << "Parent process is exiting." << endl;
    }

    return 0;
}
