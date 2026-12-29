#include "memory.h"

struct galaxy_memory_meter {
	char unused;
};
galaxy_memory_meter galaxy_memory_here = {0};

#if defined(_WIN32)
/* From this version on the function is in kernel32, which every program links. */
#define PSAPI_VERSION 2
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <psapi.h>

int64_t galaxy_memory_used(const galaxy_memory_meter *meter) {
	(void)meter;
	PROCESS_MEMORY_COUNTERS counters = {.cb = sizeof counters};
	if (!GetProcessMemoryInfo(GetCurrentProcess(), &counters, sizeof counters)) return 0;
	return (int64_t)counters.WorkingSetSize;
}

#elif defined(__linux__)
#include <stdio.h>
#include <unistd.h>

int64_t galaxy_memory_used(const galaxy_memory_meter *meter) {
	(void)meter;
	FILE *file = fopen("/proc/self/statm", "r");
	if (!file) return 0;
	/* The second number counts the pages that are in ram. */
	long long pages = 0;
	int found = fscanf(file, "%*s %lld", &pages);
	fclose(file);
	return found == 1 ? (int64_t)pages * sysconf(_SC_PAGESIZE) : 0;
}

#else
int64_t galaxy_memory_used(const galaxy_memory_meter *meter) {
	(void)meter;
	return 0;
}
#endif
