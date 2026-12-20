#include <iostream>
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>
#include "minisched.hpp"

using namespace std;

int main()
{
    int fd = shm_open(SHM_NAME, O_RDONLY, 0666);

    if (fd == -1)
    {
        cerr << "Shared memory not found!" << endl;
        return 1;
    }

    struct stat info;

    if (fstat(fd, &info) == -1)
    {
        cerr << "Unable to get shared memory information!" << endl;
        close(fd);
        return 1;
    }

    if (info.st_size < static_cast<off_t>(sizeof(SharedStatsHeader)))
    {
        cerr << "Invalid shared memory size!" << endl;
        close(fd);
        return 1;
    }

    void* ptr = mmap(
        nullptr,
        sizeof(SharedStatsHeader),
        PROT_READ,
        MAP_SHARED,
        fd,
        0
    );

    close(fd);

    if (ptr == MAP_FAILED)
    {
        cerr << "Memory mapping failed!" << endl;
        return 1;
    }

    const SharedStatsHeader* data =
        static_cast<const SharedStatsHeader*>(ptr);

    cout << "\n========== PCB TABLE ==========\n";

    cout << "Total Jobs: " << data->total_jobs << endl;
    cout << "CPU Count: " << data->cpu_count << endl;

    cout << "\nPID\tJOB ID\tSTATE\tARRIVAL\tBURST\tREMAINING\n";

    int count = data->job_count;

    if (count < 0)
        count = 0;

    if (count > MAX_JOBS)
        count = MAX_JOBS;

    for (int i = 0; i < count; i++)
    {
        const PcbEntry& job = data->jobs[i];

        cout << job.pid << "\t"
             << job.job_id << "\t"
             << job.state << "\t"
             << job.arrival_time << "\t"
             << job.burst_time << "\t"
             << job.remaining_time << endl;
    }

    cout << "===============================\n";

    munmap(ptr, sizeof(SharedStatsHeader));

    return 0;
}
