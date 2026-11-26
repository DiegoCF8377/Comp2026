#ifndef QUADRUPLES_H
#define QUADRUPLES_H

#include <stdio.h>
#include <stdbool.h>
#include <stddef.h>

#define QUAD_FIELD_SIZE 64

typedef struct {
    char operator[QUAD_FIELD_SIZE];
    char operand1[QUAD_FIELD_SIZE];
    char operand2[QUAD_FIELD_SIZE];
    char result[QUAD_FIELD_SIZE];
} Quadruple;

typedef struct {
    Quadruple *items;
    size_t count;
    size_t capacity;
} QuadrupleList;


// ==========================================
// Pending Jumps Stack
// ==========================================

typedef struct {
    size_t *items;
    size_t count;
    size_t capacity;
} PendingJumps;


// Inicialización y destrucción
bool pending_jumps_init(PendingJumps *stack, size_t initial_capacity);
void pending_jumps_destroy(PendingJumps *stack);

// Operaciones de pila
bool pending_jumps_push(PendingJumps *stack, size_t position);
bool pending_jumps_pop(PendingJumps *stack, size_t *position);
bool pending_jumps_is_empty(const PendingJumps *stack);


// ==========================================
// Quadruples
// ==========================================

bool quadruples_init(QuadrupleList *list, size_t initial_capacity);
void quadruples_destroy(QuadrupleList *list);

size_t quadruples_count(const QuadrupleList *list);

const Quadruple *quadruples_get(
    const QuadrupleList *list,
    size_t index
);

size_t quadruples_add(
    QuadrupleList *list,
    const char *operator,
    const char *operand1,
    const char *operand2,
    const char *result
);

bool quadruples_update(
    QuadrupleList *list,
    size_t index,
    const char *operator,
    const char *operand1,
    const char *operand2,
    const char *result
);

bool quadruples_set_result(
    QuadrupleList *list,
    size_t index,
    const char *result
);

void quadruples_print(const QuadrupleList *list, FILE *output);


// ==========================================
// Jump Generation
// ==========================================

size_t get_current_position(const QuadrupleList *list);

size_t add_gotoF(
    QuadrupleList *list,
    const char *condition
);

size_t add_gotoV(
    QuadrupleList *list,
    const char *condition
);

size_t add_goto(QuadrupleList *list);

bool push_current_position(
    PendingJumps *stack,
    const QuadrupleList *list,
    int difference
);


bool fill_quadruplePQ(
    PendingJumps *stack,
    QuadrupleList *list
);

#endif