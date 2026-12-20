#include <iostream>
#include <fcntl.h>
#include <sys/mman.h>
#include <unistd.h>
#include "minisched.hpp"

using namespace std;

int main()
{
    int fd = shm_open(SHM_NAME, O_CREAT | O_RDWR, 0666);

    if (fd == -1)
    {
        cout << "Shared memory creation failed!" << endl;
        return 1;
    }

    if (ftruncate(fd, sizeof(SharedStatsHeader)) == -1)
    {
        cout << "Memory size setting failed!" << endl;
        close(fd);
        return 1;
    }

    void* ptr = mmap(
        nullptr,
        sizeof(SharedStatsHeader),
        PROT_READ | PROT_WRITE,
        MAP_SHARED,
        fd,
        0
    );

    if (ptr == MAP_FAILED)
    {
        cout << "Memory mapping failed!" << endl;
        close(fd);
        return 1;
    }

    SharedStatsHeader* data =
        static_cast<SharedStatsHeader*>(ptr);

    data->magic = 1234;
    data->job_count = 1;
    data->cpu_count = 1;
    data->total_jobs = 1;

    data->jobs[0].pid = 1001;
    data->jobs[0].job_id = 1;
    data->jobs[0].state = 1;
    data->jobs[0].arrival_time = 0;
    data->jobs[0].burst_time = 5;
    data->jobs[0].remaining_time = 2;

    cout << "Shared memory created successfully!" << endl;

    munmap(ptr, sizeof(SharedStatsHeader));
    close(fd);

    return 0;
}
