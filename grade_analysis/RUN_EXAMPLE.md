# Grade Analysis Running Example

## Build

```bash
gcc main.c student_list.c grade_service.c -o grade_analysis
gcc test_grade_unit.c student_list.c grade_service.c -o test_grade_unit
gcc test_grade_integration.c student_list.c grade_service.c -o test_grade_integration
```

## Sample Input File

`sample_grade_input.dat`:

```text
5 3
math english computer
001 Wang 78 77 90
002 Zhang 89 67 88
003 Li 56 66 78
004 Huang 89 86 85
005 Li 67 88 76
```

First line means: student count and course count. Second line stores course names. Each following line stores id, name and scores.

## Interactive Example

```text
==== Grade Analysis System ====
1. Load data from file
2. Show all students
3. Sort by course
4. Sort by average
5. Show course statistics
6. Query by id
7. Query by name
8. Save current result
0. Exit
Choose: 1
Input file name: sample_grade_input.dat
Loaded 5 students.
```

Sort by average:

```text
Choose: 4
student_count:5 course_count:3
004 Huang math:89 english:86 computer:85 average:86.67
002 Zhang math:89 english:67 computer:88 average:81.33
001 Wang math:78 english:77 computer:90 average:81.67
005 Li math:67 english:88 computer:76 average:77.00
003 Li math:56 english:66 computer:78 average:66.67
```

Query duplicated name:

```text
Choose: 7
Input name: Li
Found 2 student(s):
003 Li math:56 english:66 computer:78 average:66.67
005 Li math:67 english:88 computer:76 average:77.00
```

## Tests

```bash
./test_grade_unit
./test_grade_integration
```

Expected key output:

```text
grade unit tests passed
grade integration tests passed
```
