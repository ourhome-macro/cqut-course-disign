#include "student_list.h"

#include <string.h>

void student_list_init(StudentList *list)
{
    int i;

    if (list == 0) {
        return;
    }

    list->size = 0;
    list->course_count = 0;
    for (i = 0; i < MAX_COURSES; i++) {
        list->course_names[i][0] = '\0';
    }
}

void student_list_clear(StudentList *list)
{
    student_list_init(list);
}

int student_list_set_courses(StudentList *list, int course_count, const char course_names[][MAX_COURSE_NAME_LEN])
{
    int i;

    if (list == 0 || course_names == 0) {
        return 0;
    }
    if (course_count <= 0 || course_count > MAX_COURSES) {
        return 0;
    }

    list->course_count = course_count;
    for (i = 0; i < course_count; i++) {
        strncpy(list->course_names[i], course_names[i], MAX_COURSE_NAME_LEN - 1);
        list->course_names[i][MAX_COURSE_NAME_LEN - 1] = '\0';
    }

    return 1;
}

int student_list_add(StudentList *list, const Student *student)
{
    if (list == 0 || student == 0) {
        return 0;
    }
    if (list->size >= MAX_STUDENTS) {
        return 0;
    }

    list->students[list->size] = *student;
    list->size++;
    return 1;
}

int student_list_size(const StudentList *list)
{
    return list == 0 ? 0 : list->size;
}

Student *student_list_get(StudentList *list, int index)
{
    if (list == 0 || index < 0 || index >= list->size) {
        return 0;
    }
    return &list->students[index];
}

const Student *student_list_get_const(const StudentList *list, int index)
{
    if (list == 0 || index < 0 || index >= list->size) {
        return 0;
    }
    return &list->students[index];
}

void student_list_swap(StudentList *list, int first_index, int second_index)
{
    Student temp_student;

    if (list == 0) {
        return;
    }
    if (first_index < 0 || first_index >= list->size || second_index < 0 || second_index >= list->size) {
        return;
    }
    if (first_index == second_index) {
        return;
    }

    temp_student = list->students[first_index];
    list->students[first_index] = list->students[second_index];
    list->students[second_index] = temp_student;
}

int student_list_find_by_id(const StudentList *list, const char *id)
{
    int i;

    if (list == 0 || id == 0) {
        return -1;
    }

    for (i = 0; i < list->size; i++) {
        if (strcmp(list->students[i].id, id) == 0) {
            return i;
        }
    }

    return -1;
}

int student_list_find_by_name(const StudentList *list, const char *name, int result_indexes[], int max_results)
{
    int i;
    int result_count = 0;

    if (list == 0 || name == 0 || result_indexes == 0 || max_results <= 0) {
        return 0;
    }

    for (i = 0; i < list->size && result_count < max_results; i++) {
        if (strcmp(list->students[i].name, name) == 0) {
            result_indexes[result_count] = i;
            result_count++;
        }
    }

    return result_count;
}
