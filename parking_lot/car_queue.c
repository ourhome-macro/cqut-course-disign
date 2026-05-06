#include "car_queue.h"

#include <string.h>

void car_queue_init(CarQueue *queue)
{
    if (queue == 0) {
        return;
    }
    queue->front = 0;
    queue->rear = 0;
    queue->size = 0;
}

int car_queue_is_empty(const CarQueue *queue)
{
    return queue == 0 || queue->size == 0;
}

int car_queue_is_full(const CarQueue *queue)
{
    return queue != 0 && queue->size >= MAX_PAVEMENT;
}

int car_queue_size(const CarQueue *queue)
{
    return queue == 0 ? 0 : queue->size;
}

int car_queue_enqueue(CarQueue *queue, const Car *car)
{
    if (queue == 0 || car == 0 || car_queue_is_full(queue)) {
        return 0;
    }
    queue->cars[queue->rear] = *car;
    queue->rear = (queue->rear + 1) % MAX_PAVEMENT;
    queue->size++;
    return 1;
}

int car_queue_dequeue(CarQueue *queue, Car *car)
{
    if (queue == 0 || car_queue_is_empty(queue)) {
        return 0;
    }
    if (car != 0) {
        *car = queue->cars[queue->front];
    }
    queue->front = (queue->front + 1) % MAX_PAVEMENT;
    queue->size--;
    return 1;
}

const Car *car_queue_get_const(const CarQueue *queue, int index)
{
    int real_index;

    if (queue == 0 || index < 0 || index >= queue->size) {
        return 0;
    }

    real_index = (queue->front + index) % MAX_PAVEMENT;
    return &queue->cars[real_index];
}

int car_queue_find_license(const CarQueue *queue, const char *license)
{
    int i;

    if (queue == 0 || license == 0) {
        return -1;
    }

    for (i = 0; i < queue->size; i++) {
        const Car *car = car_queue_get_const(queue, i);
        if (car != 0 && strcmp(car->license, license) == 0) {
            return i;
        }
    }

    return -1;
}
