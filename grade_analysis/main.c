#include <stdio.h>
#include <string.h>

#include "grade_service.h"

static void print_menu(void)
{
    printf("\n==== Grade Analysis System ====\n");
    printf("1. Load data from file\n");
    printf("2. Show all students\n");
    printf("3. Sort by course\n");
    printf("4. Sort by average\n");
    printf("5. Show course statistics\n");
    printf("6. Query by id\n");
    printf("7. Query by name\n");
    printf("8. Save current result\n");
    printf("0. Exit\n");
    printf("Choose: ");
}

static void show_courses(const StudentList *student_list)
{
    int i;

    printf("Courses:\n");
    for (i = 0; i < student_list->course_count; i++) {
        printf("%d. %s\n", i + 1, student_list->course_names[i]);
    }
}

static void handle_sort_by_course(StudentList *student_list)
{
    int course_number;

    if (student_list_size(student_list) == 0) {
        printf("No data loaded.\n");
        return;
    }

    show_courses(student_list);
    printf("Course number: ");
    if (scanf("%d", &course_number) != 1 || course_number < 1 || course_number > student_list->course_count) {
        printf("Invalid course number.\n");
        return;
    }

    grade_service_sort_by_course(student_list, course_number - 1, 1);
    grade_service_print_all(student_list, stdout);
}

static void handle_course_stats(const StudentList *student_list)
{
    int course_number;
    CourseStats stats;

    if (student_list_size(student_list) == 0) {
        printf("No data loaded.\n");
        return;
    }

    show_courses(student_list);
    printf("Course number: ");
    if (scanf("%d", &course_number) != 1 || course_number < 1 || course_number > student_list->course_count) {
        printf("Invalid course number.\n");
        return;
    }

    if (!grade_service_get_course_stats(student_list, course_number - 1, &stats)) {
        printf("Cannot calculate statistics.\n");
        return;
    }

    printf("Course: %s\n", student_list->course_names[course_number - 1]);
    printf("Average: %.2f\n", stats.average);
    printf("Highest: %d\n", stats.highest_score);
    printf("Lowest: %d\n", stats.lowest_score);
    printf("Fail: %d\n", stats.fail_count);
    printf("60-69: %d\n", stats.range_60_69_count);
    printf("70-79: %d\n", stats.range_70_79_count);
    printf("80-89: %d\n", stats.range_80_89_count);
    printf("90-100: %d\n", stats.range_90_100_count);
}

static void handle_query_by_id(const StudentList *student_list)
{
    char id[MAX_ID_LEN];
    int index;

    printf("Input id: ");
    scanf("%15s", id);
    index = grade_service_query_by_id(student_list, id);
    if (index < 0) {
        printf("Student not found.\n");
        return;
    }
    grade_service_print_student(student_list, index, stdout);
}

static void handle_query_by_name(const StudentList *student_list)
{
    char name[MAX_NAME_LEN];
    int result_indexes[MAX_STUDENTS];
    int result_count;
    int i;

    printf("Input name: ");
    scanf("%31s", name);
    result_count = grade_service_query_by_name(student_list, name, result_indexes, MAX_STUDENTS);
    if (result_count == 0) {
        printf("Student not found.\n");
        return;
    }
    printf("Found %d student(s):\n", result_count);
    for (i = 0; i < result_count; i++) {
        grade_service_print_student(student_list, result_indexes[i], stdout);
    }
}

int main(void)
{
    StudentList student_list;
    int choice;
    char file_name[128];

    student_list_init(&student_list);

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
            printf("Input file name: ");
            scanf("%127s", file_name);
            if (grade_service_load_from_file(&student_list, file_name)) {
                printf("Loaded %d students.\n", student_list_size(&student_list));
            } else {
                printf("Load failed.\n");
            }
            break;
        case 2:
            grade_service_print_all(&student_list, stdout);
            break;
        case 3:
            handle_sort_by_course(&student_list);
            break;
        case 4:
            grade_service_sort_by_average(&student_list, 1);
            grade_service_print_all(&student_list, stdout);
            break;
        case 5:
            handle_course_stats(&student_list);
            break;
        case 6:
            handle_query_by_id(&student_list);
            break;
        case 7:
            handle_query_by_name(&student_list);
            break;
        case 8:
            printf("Output file name: ");
            scanf("%127s", file_name);
            printf(grade_service_save_students(&student_list, file_name) ? "Saved.\n" : "Save failed.\n");
            break;
        default:
            printf("Unknown choice.\n");
            break;
        }
    }

    return 0;
}
