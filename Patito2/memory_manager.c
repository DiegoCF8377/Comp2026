#include <stdio.h>
#include "memory_manager.h"

/* Global memory */
static int global_int = 1000;
static int global_float = 2000;

/* Local memory */
static int local_int = 3000;
static int local_float = 4000;

/* Temporal memory */
static int temporal_int = 5000;
static int temporal_float = 6000;

/* Constant memory */
static int constant_int = 7000;
static int constant_float = 8000;
static int constant_string = 9000;


/* Reiniciar los contadores de memoria */
void initialize_memory(void) {

    global_int = 1000;
    global_float = 2000;

    local_int = 3000;
    local_float = 4000;

    temporal_int = 5000;
    temporal_float = 6000;

    constant_int = 7000;
    constant_float = 8000;
    constant_string = 9000;
}


/* Asignar una dirección virtual */
int allocate_memory(
    MemorySegment segment,
    DataType type
) {

    switch (segment) {

        case GLOBAL:

            if (type == TYPE_INT)
                return global_int++;

            if (type == TYPE_FLOAT)
                return global_float++;

            break;


        case LOCAL:

            if (type == TYPE_INT)
                return local_int++;

            if (type == TYPE_FLOAT)
                return local_float++;

            break;


        case TEMPORAL:

            if (type == TYPE_INT)
                return temporal_int++;

            if (type == TYPE_FLOAT)
                return temporal_float++;

            break;


        case CONSTANT:

            if (type == TYPE_INT)
                return constant_int++;

            if (type == TYPE_FLOAT)
                return constant_float++;

            if (type == TYPE_STRING)
                return constant_string++;

            break;
    }

    fprintf(
        stderr,
        "[MEMORY ERROR] Unsupported memory segment or data type.\n"
    );

    return -1;
}