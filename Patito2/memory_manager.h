#ifndef MEMORY_MANAGER_H
#define MEMORY_MANAGER_H

typedef enum {
    TYPE_INT,
    TYPE_FLOAT,
    TYPE_STRING
} DataType;

typedef enum {
    GLOBAL,
    LOCAL,
    TEMPORAL,
    CONSTANT
} MemorySegment;

void initialize_memory();

int allocate_memory(
    MemorySegment segment,
    DataType type
);

#endif