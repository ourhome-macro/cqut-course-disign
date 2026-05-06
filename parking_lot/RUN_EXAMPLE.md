# Parking Lot Running Example

## Build

```bash
gcc main.c car_stack.c car_queue.c parking_service.c -o parking_lot
gcc test_parking_unit.c car_stack.c car_queue.c parking_service.c -o test_parking_unit
gcc test_parking_integration.c car_stack.c car_queue.c parking_service.c -o test_parking_integration
```

## Interactive Example

Parking spaces are managed by stack. Pavement is managed by queue. Default parking capacity is `MAX_STOP = 5`.

```text
==== Parking Lot System ====
1. Car arrives
2. Car leaves
3. Show status
0. Exit
Choose: 1
Input license: JF001
Car JF001 enters parking space 1.
```

After entering `JF001` to `JF006`:

```text
Car JF005 enters parking space 5.
Parking lot is full, car JF006 waits on pavement position 1.
```

When `JF003` leaves:

```text
Choose: 2
Input license: JF003
Car JF005 temporarily leaves parking space.
Car JF004 temporarily leaves parking space.
Car JF003 leaves parking lot.
Car JF004 returns to parking space 3.
Car JF005 returns to parking space 4.
Car JF006 moves from pavement to parking space 5.
```

Show status:

```text
Choose: 3
Parking spaces:
  1 space: JF001
  2 space: JF002
  3 space: JF004
  4 space: JF005
  5 space: JF006
Pavement queue:
  empty
```

## Tests

```bash
./test_parking_unit
./test_parking_integration
```

Expected key output:

```text
parking unit tests passed
parking integration tests passed
```
