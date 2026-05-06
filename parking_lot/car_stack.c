#include "car_stack.h"

#include <string.h>

void car_stack_init(CarStack *stack)
{
    if (stack == 0) {
        return;
    }
    stack->top = -1;
}

int car_stack_is_empty(const CarStack *stack)
{
    return stack == 0 || stack->top < 0;
}

int car_stack_is_full(const CarStack *stack)
{
    return stack != 0 && stack->top >= MAX_STOP - 1;
}

int car_stack_size(const CarStack *stack)
{
    return stack == 0 ? 0 : stack->top + 1;
}

int car_stack_push(CarStack *stack, const Car *car)
{
    if (stack == 0 || car == 0 || car_stack_is_full(stack)) {
        return 0;
    }
    stack->top++;
    stack->cars[stack->top] = *car;
    return 1;
}

int car_stack_pop(CarStack *stack, Car *car)
{
    if (stack == 0 || car_stack_is_empty(stack)) {
        return 0;
    }
    if (car != 0) {
        *car = stack->cars[stack->top];
    }
    stack->top--;
    return 1;
}

Car *car_stack_get(CarStack *stack, int index)
{
    if (stack == 0 || index < 0 || index > stack->top) {
        return 0;
    }
    return &stack->cars[index];
}

const Car *car_stack_get_const(const CarStack *stack, int index)
{
    if (stack == 0 || index < 0 || index > stack->top) {
        return 0;
    }
    return &stack->cars[index];
}

int car_stack_find_license(const CarStack *stack, const char *license)
{
    int i;

    if (stack == 0 || license == 0) {
        return -1;
    }

    for (i = 0; i <= stack->top; i++) {
        if (strcmp(stack->cars[i].license, license) == 0) {
            return i;
        }
    }

    return -1;
}
