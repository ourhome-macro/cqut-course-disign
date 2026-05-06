#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "parking_service.h"

static Car make_car(const char *license)
{
    Car car;
    memset(&car, 0, sizeof(Car));
    strcpy(car.license, license);
    car.state = 's';
    return car;
}

static void test_stack(void)
{
    CarStack stack;
    Car car;

    car_stack_init(&stack);
    car = make_car("JF001");
    assert(car_stack_push(&stack, &car));
    assert(car_stack_size(&stack) == 1);
    assert(car_stack_find_license(&stack, "JF001") == 0);
    assert(car_stack_pop(&stack, &car));
    assert(strcmp(car.license, "JF001") == 0);
    assert(car_stack_is_empty(&stack));
}

static void test_queue(void)
{
    CarQueue queue;
    Car car;

    car_queue_init(&queue);
    car = make_car("JF001");
    car.state = 'p';
    assert(car_queue_enqueue(&queue, &car));
    car = make_car("JF002");
    car.state = 'p';
    assert(car_queue_enqueue(&queue, &car));
    assert(car_queue_size(&queue) == 2);
    assert(car_queue_dequeue(&queue, &car));
    assert(strcmp(car.license, "JF001") == 0);
}

static void test_arrive(void)
{
    ParkingLot parking_lot;

    parking_service_init(&parking_lot);
    assert(parking_service_arrive(&parking_lot, "JF001", stdout));
    assert(parking_service_arrive(&parking_lot, "JF002", stdout));
    assert(car_stack_size(&parking_lot.stopping_stack) == 2);
}

int main(void)
{
    test_stack();
    test_queue();
    test_arrive();
    printf("parking unit tests passed\n");
    return 0;
}
