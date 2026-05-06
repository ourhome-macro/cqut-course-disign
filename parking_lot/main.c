#include <stdio.h>

#include "parking_service.h"

static void print_menu(void)
{
    printf("\n==== Parking Lot System ====\n");
    printf("1. Car arrives\n");
    printf("2. Car leaves\n");
    printf("3. Show status\n");
    printf("0. Exit\n");
    printf("Choose: ");
}

int main(void)
{
    ParkingLot parking_lot;
    int choice;
    char license[MAX_LICENSE_LEN];

    parking_service_init(&parking_lot);

    while (1) {
        print_menu();
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input.\n");
            return 0;
        }

        if (choice == 0) {
            break;
        }

        switch (choice) {
        case 1:
            printf("Input license: ");
            scanf("%23s", license);
            parking_service_arrive(&parking_lot, license, stdout);
            break;
        case 2:
            printf("Input license: ");
            scanf("%23s", license);
            parking_service_leave(&parking_lot, license, stdout);
            break;
        case 3:
            parking_service_show_status(&parking_lot, stdout);
            break;
        default:
            printf("Unknown choice.\n");
            break;
        }
    }

    return 0;
}
