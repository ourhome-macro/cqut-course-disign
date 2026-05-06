#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "parking_service.h"

int main(void)
{
    ParkingLot parking_lot;

    parking_service_init(&parking_lot);
    assert(parking_service_arrive(&parking_lot, "JF001", stdout));
    assert(parking_service_arrive(&parking_lot, "JF002", stdout));
    assert(parking_service_arrive(&parking_lot, "JF003", stdout));
    assert(parking_service_arrive(&parking_lot, "JF004", stdout));
    assert(parking_service_arrive(&parking_lot, "JF005", stdout));
    assert(parking_service_arrive(&parking_lot, "JF006", stdout));
    assert(car_stack_size(&parking_lot.stopping_stack) == MAX_STOP);
    assert(car_queue_size(&parking_lot.pavement_queue) == 1);

    assert(parking_service_leave(&parking_lot, "JF003", stdout));
    assert(car_stack_size(&parking_lot.stopping_stack) == MAX_STOP);
    assert(car_queue_is_empty(&parking_lot.pavement_queue));
    assert(car_stack_find_license(&parking_lot.stopping_stack, "JF006") == MAX_STOP - 1);

    printf("parking integration tests passed\n");
    return 0;
}
