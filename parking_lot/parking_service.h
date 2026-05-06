#ifndef PARKING_SERVICE_H
#define PARKING_SERVICE_H

#include <stdio.h>

#include "car_queue.h"
#include "car_stack.h"

typedef struct {
    CarStack stopping_stack;
    CarQueue pavement_queue;
} ParkingLot;

void parking_service_init(ParkingLot *parking_lot);
int parking_service_arrive(ParkingLot *parking_lot, const char *license, FILE *output);
int parking_service_leave(ParkingLot *parking_lot, const char *license, FILE *output);
void parking_service_show_status(const ParkingLot *parking_lot, FILE *output);
int parking_service_has_car(const ParkingLot *parking_lot, const char *license);

#endif
