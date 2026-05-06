#ifndef CAR_STACK_H
#define CAR_STACK_H

#define MAX_LICENSE_LEN 24
#define MAX_STOP 5

typedef struct {
    char license[MAX_LICENSE_LEN];
    char state;
} Car;

typedef struct {
    Car cars[MAX_STOP];
    int top;
} CarStack;

void car_stack_init(CarStack *stack);
int car_stack_is_empty(const CarStack *stack);
int car_stack_is_full(const CarStack *stack);
int car_stack_size(const CarStack *stack);
int car_stack_push(CarStack *stack, const Car *car);
int car_stack_pop(CarStack *stack, Car *car);
Car *car_stack_get(CarStack *stack, int index);
const Car *car_stack_get_const(const CarStack *stack, int index);
int car_stack_find_license(const CarStack *stack, const char *license);

#endif
