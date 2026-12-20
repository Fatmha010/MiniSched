#ifndef MINISCHED_HPP
#define MINISCHED_HPP

#define SHM_NAME "/minisched_stats"
#define FIFO_PATH "/tmp/ms_cmd"
#define MAX_JOBS 100

struct PcbEntry {
  int pid;
  int job_id;
  int state;
  int arrival_time;
  int burst_time;
  int remaining_time;
};

 struct SharedStatsHeader {
  int magic;
  int job_count;
  int cpu_count;
  int total_jobs;
  PcbEntry jobs[MAX_JOBS];
};

#endif
