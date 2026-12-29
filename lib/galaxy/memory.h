#include <zane_ffi.h>

typedef struct galaxy_memory_meter galaxy_memory_meter;
extern galaxy_memory_meter galaxy_memory_here;

/* The bytes of the program that are in ram now, or 0 when the system does not
   tell. */
int64_t galaxy_memory_used(const galaxy_memory_meter *meter);
