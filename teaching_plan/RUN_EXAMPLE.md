# Teaching Plan Running Example

## Build

```bash
gcc main.c course_graph.c teaching_service.c -o teaching_plan
gcc test_teaching_unit.c course_graph.c teaching_service.c -o test_teaching_unit
gcc test_teaching_integration.c course_graph.c teaching_service.c -o test_teaching_integration
```

## Sample Input File

`sample_courses.dat`:

```text
4 8 6
C01 3 0
C02 3 0
C03 4 1 C01
C04 2 1 C01
C05 3 2 C02 C03
C06 2 1 C04
```

First line means: semester count, credit limit of each semester and course count. Each following line stores course id, credit, prerequisite count and prerequisite course ids.

## Interactive Example

```text
==== Teaching Plan System ====
1. Load courses from file
2. Build balanced plan
3. Build front-loaded plan
4. Show current plan
5. Save current plan
0. Exit
Choose: 1
Input file name: sample_courses.dat
Loaded 6 courses.
```

Build front-loaded plan:

```text
Choose: 3
Teaching plan: 4 semesters, credit limit 8
Semester 1, credits 6: C01(3) C02(3)
Semester 2, credits 6: C03(4) C04(2)
Semester 3, credits 5: C05(3) C06(2)
Semester 4, credits 0: empty
```

Build balanced plan may place courses later to reduce overload:

```text
Choose: 2
Teaching plan: 4 semesters, credit limit 8
Semester 1, credits 3: C01(3)
Semester 2, credits 3: C02(3)
Semester 3, credits 6: C03(4) C04(2)
Semester 4, credits 5: C05(3) C06(2)
```

## Tests

```bash
./test_teaching_unit
./test_teaching_integration
```

Expected key output:

```text
teaching unit tests passed
teaching integration tests passed
```
