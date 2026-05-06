#ifndef CAR_QUEUE_H
#define CAR_QUEUE_H

#include "car_stack.h"

#define MAX_PAVEMENT 100

typedef struct {
    Car cars[MAX_PAVEMENT];
    int front;
    int rear;
    int size;
} CarQueue;

void car_queue_init(CarQueue *queue);
int car_queue_is_empty(const CarQueue *queue);
int car_queue_is_full(const CarQueue *queue);
int car_queue_size(const CarQueue *queue);
int car_queue_enqueue(CarQueue *queue, const Car *car);
int car_queue_dequeue(CarQueue *queue, Car *car);
const Car *car_queue_get_const(const CarQueue *queue, int index);
int car_queue_find_license(const CarQueue *queue, const char *license);

#endif
