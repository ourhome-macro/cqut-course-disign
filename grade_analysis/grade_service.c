#include "grade_service.h"

#include <string.h>

static int is_valid_score(int score)
{
    return score >= 0 && score <= 100;
}

void grade_service_update_averages(StudentList *list)
{
    int i;
    int j;

    if (list == 0 || list->course_count <= 0) {
        return;
    }

    for (i = 0; i < student_list_size(list); i++) {
        Student *student = student_list_get(list, i);
        int total_score = 0;
        for (j = 0; j < list->course_count; j++) {
            total_score += student->scores[j];
        }
        student->average = (double)total_score / list->course_count;
    }
}

int grade_service_add_student(StudentList *list, const Student *student)
{
    int i;
    Student copy_student;

    if (list == 0 || student == 0 || list->course_count <= 0) {
        return 0;
    }

    copy_student = *student;
    for (i = 0; i < list->course_count; i++) {
        if (!is_valid_score(copy_student.scores[i])) {
            return 0;
        }
    }

    if (!student_list_add(list, &copy_student)) {
        return 0;
    }
    grade_service_update_averages(list);
    return 1;
}

int grade_service_load_from_file(StudentList *list, const char *file_name)
{
    FILE *file;
    int student_count;
    int course_count;
    int i;
    int j;
    char course_names[MAX_COURSES][MAX_COURSE_NAME_LEN];

    if (list == 0 || file_name == 0) {
        return 0;
    }

    file = fopen(file_name, "r");
    if (file == 0) {
        return 0;
    }

    if (fscanf(file, "%d %d", &student_count, &course_count) != 2) {
        fclose(file);
        return 0;
    }
    if (student_count < 0 || student_count > MAX_STUDENTS || course_count <= 0 || course_count > MAX_COURSES) {
        fclose(file);
        return 0;
    }

    for (i = 0; i < course_count; i++) {
        if (fscanf(file, "%31s", course_names[i]) != 1) {
            fclose(file);
            return 0;
        }
    }

    student_list_clear(list);
    if (!student_list_set_courses(list, course_count, course_names)) {
        fclose(file);
        return 0;
    }

    for (i = 0; i < student_count; i++) {
        Student student;
        memset(&student, 0, sizeof(Student));
        if (fscanf(file, "%15s %31s", student.id, student.name) != 2) {
            fclose(file);
            return 0;
        }
        for (j = 0; j < course_count; j++) {
            if (fscanf(file, "%d", &student.scores[j]) != 1 || !is_valid_score(student.scores[j])) {
                fclose(file);
                return 0;
            }
        }
        if (!student_list_add(list, &student)) {
            fclose(file);
            return 0;
        }
    }

    fclose(file);
    grade_service_update_averages(list);
    return 1;
}

int grade_service_save_students(const StudentList *list, const char *file_name)
{
    FILE *file;

    if (list == 0 || file_name == 0) {
        return 0;
    }

    file = fopen(file_name, "w");
    if (file == 0) {
        return 0;
    }

    grade_service_print_all(list, file);
    fclose(file);
    return 1;
}

void grade_service_sort_by_course(StudentList *list, int course_index, int descending)
{
    int i;
    int j;

    if (list == 0 || course_index < 0 || course_index >= list->course_count) {
        return;
    }

    for (i = 0; i < student_list_size(list) - 1; i++) {
        for (j = 0; j < student_list_size(list) - 1 - i; j++) {
            const Student *left_student = student_list_get_const(list, j);
            const Student *right_student = student_list_get_const(list, j + 1);
            int should_swap = descending ? left_student->scores[course_index] < right_student->scores[course_index]
                                         : left_student->scores[course_index] > right_student->scores[course_index];
            if (should_swap) {
                student_list_swap(list, j, j + 1);
            }
        }
    }
}

void grade_service_sort_by_average(StudentList *list, int descending)
{
    int i;
    int j;

    if (list == 0) {
        return;
    }

    grade_service_update_averages(list);
    for (i = 0; i < student_list_size(list) - 1; i++) {
        for (j = 0; j < student_list_size(list) - 1 - i; j++) {
            const Student *left_student = student_list_get_const(list, j);
            const Student *right_student = student_list_get_const(list, j + 1);
            int should_swap = descending ? left_student->average < right_student->average
                                         : left_student->average > right_student->average;
            if (should_swap) {
                student_list_swap(list, j, j + 1);
            }
        }
    }
}

int grade_service_get_course_stats(const StudentList *list, int course_index, CourseStats *stats)
{
    int i;
    int total_score = 0;

    if (list == 0 || stats == 0 || course_index < 0 || course_index >= list->course_count || list->size <= 0) {
        return 0;
    }

    memset(stats, 0, sizeof(CourseStats));
    stats->highest_score = list->students[0].scores[course_index];
    stats->lowest_score = list->students[0].scores[course_index];

    for (i = 0; i < list->size; i++) {
        int score = list->students[i].scores[course_index];
        total_score += score;
        if (score > stats->highest_score) {
            stats->highest_score = score;
        }
        if (score < stats->lowest_score) {
            stats->lowest_score = score;
        }
        if (score < 60) {
            stats->fail_count++;
        } else if (score < 70) {
            stats->range_60_69_count++;
        } else if (score < 80) {
            stats->range_70_79_count++;
        } else if (score < 90) {
            stats->range_80_89_count++;
        } else {
            stats->range_90_100_count++;
        }
    }

    stats->average = (double)total_score / list->size;
    return 1;
}

void grade_service_print_student(const StudentList *list, int index, FILE *output)
{
    int i;
    const Student *student;

    if (list == 0 || output == 0) {
        return;
    }

    student = student_list_get_const(list, index);
    if (student == 0) {
        return;
    }

    fprintf(output, "%s %s", student->id, student->name);
    for (i = 0; i < list->course_count; i++) {
        fprintf(output, " %s:%d", list->course_names[i], student->scores[i]);
    }
    fprintf(output, " average:%.2f\n", student->average);
}

void grade_service_print_all(const StudentList *list, FILE *output)
{
    int i;

    if (list == 0 || output == 0) {
        return;
    }

    fprintf(output, "student_count:%d course_count:%d\n", list->size, list->course_count);
    for (i = 0; i < list->size; i++) {
        grade_service_print_student(list, i, output);
    }
}

int grade_service_query_by_id(const StudentList *list, const char *id)
{
    return student_list_find_by_id(list, id);
}

int grade_service_query_by_name(const StudentList *list, const char *name, int result_indexes[], int max_results)
{
    return student_list_find_by_name(list, name, result_indexes, max_results);
}
