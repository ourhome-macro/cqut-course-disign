#include "parking_service.h"

#include <string.h>

void parking_service_init(ParkingLot *parking_lot)
{
    if (parking_lot == 0) {
        return;
    }
    car_stack_init(&parking_lot->stopping_stack);
    car_queue_init(&parking_lot->pavement_queue);
}

int parking_service_has_car(const ParkingLot *parking_lot, const char *license)
{
    if (parking_lot == 0 || license == 0) {
        return 0;
    }
    return car_stack_find_license(&parking_lot->stopping_stack, license) >= 0 ||
           car_queue_find_license(&parking_lot->pavement_queue, license) >= 0;
}

int parking_service_arrive(ParkingLot *parking_lot, const char *license, FILE *output)
{
    Car car;

    if (parking_lot == 0 || license == 0) {
        return 0;
    }
    if (parking_service_has_car(parking_lot, license)) {
        fprintf(output, "Car %s already exists.\n", license);
        return 0;
    }

    memset(&car, 0, sizeof(Car));
    strncpy(car.license, license, MAX_LICENSE_LEN - 1);

    if (!car_stack_is_full(&parking_lot->stopping_stack)) {
        car.state = 's';
        car_stack_push(&parking_lot->stopping_stack, &car);
        fprintf(output, "Car %s enters parking space %d.\n", car.license, car_stack_size(&parking_lot->stopping_stack));
        return 1;
    }

    car.state = 'p';
    if (!car_queue_enqueue(&parking_lot->pavement_queue, &car)) {
        fprintf(output, "Pavement is full, car %s cannot wait.\n", car.license);
        return 0;
    }
    fprintf(output, "Parking lot is full, car %s waits on pavement position %d.\n", car.license, car_queue_size(&parking_lot->pavement_queue));
    return 1;
}

int parking_service_leave(ParkingLot *parking_lot, const char *license, FILE *output)
{
    CarStack buffer_stack;
    Car car;
    int target_index;

    if (parking_lot == 0 || license == 0) {
        return 0;
    }

    target_index = car_stack_find_license(&parking_lot->stopping_stack, license);
    if (target_index < 0) {
        fprintf(output, "Car %s is not in parking spaces.\n", license);
        return 0;
    }

    car_stack_init(&buffer_stack);
    while (car_stack_size(&parking_lot->stopping_stack) - 1 > target_index) {
        car_stack_pop(&parking_lot->stopping_stack, &car);
        fprintf(output, "Car %s temporarily leaves parking space.\n", car.license);
        car_stack_push(&buffer_stack, &car);
    }

    car_stack_pop(&parking_lot->stopping_stack, &car);
    fprintf(output, "Car %s leaves parking lot.\n", car.license);

    while (!car_stack_is_empty(&buffer_stack)) {
        car_stack_pop(&buffer_stack, &car);
        car.state = 's';
        car_stack_push(&parking_lot->stopping_stack, &car);
        fprintf(output, "Car %s returns to parking space %d.\n", car.license, car_stack_size(&parking_lot->stopping_stack));
    }

    if (!car_queue_is_empty(&parking_lot->pavement_queue) && !car_stack_is_full(&parking_lot->stopping_stack)) {
        car_queue_dequeue(&parking_lot->pavement_queue, &car);
        car.state = 's';
        car_stack_push(&parking_lot->stopping_stack, &car);
        fprintf(output, "Car %s moves from pavement to parking space %d.\n", car.license, car_stack_size(&parking_lot->stopping_stack));
    }

    return 1;
}

void parking_service_show_status(const ParkingLot *parking_lot, FILE *output)
{
    int i;

    if (parking_lot == 0 || output == 0) {
        return;
    }

    fprintf(output, "Parking spaces:\n");
    if (car_stack_is_empty(&parking_lot->stopping_stack)) {
        fprintf(output, "  empty\n");
    }
    for (i = 0; i < car_stack_size(&parking_lot->stopping_stack); i++) {
        const Car *car = car_stack_get_const(&parking_lot->stopping_stack, i);
        fprintf(output, "  %d space: %s\n", i + 1, car->license);
    }

    fprintf(output, "Pavement queue:\n");
    if (car_queue_is_empty(&parking_lot->pavement_queue)) {
        fprintf(output, "  empty\n");
    }
    for (i = 0; i < car_queue_size(&parking_lot->pavement_queue); i++) {
        const Car *car = car_queue_get_const(&parking_lot->pavement_queue, i);
        fprintf(output, "  %d position: %s\n", i + 1, car->license);
    }
}
