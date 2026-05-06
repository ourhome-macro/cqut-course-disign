#ifndef GRADE_SERVICE_H
#define GRADE_SERVICE_H

#include <stdio.h>

#include "student_list.h"

typedef struct {
    double average;
    int highest_score;
    int lowest_score;
    int fail_count;
    int range_60_69_count;
    int range_70_79_count;
    int range_80_89_count;
    int range_90_100_count;
} CourseStats;

void grade_service_update_averages(StudentList *list);
int grade_service_load_from_file(StudentList *list, const char *file_name);
int grade_service_save_students(const StudentList *list, const char *file_name);
int grade_service_add_student(StudentList *list, const Student *student);
void grade_service_sort_by_course(StudentList *list, int course_index, int descending);
void grade_service_sort_by_average(StudentList *list, int descending);
int grade_service_get_course_stats(const StudentList *list, int course_index, CourseStats *stats);
void grade_service_print_student(const StudentList *list, int index, FILE *output);
void grade_service_print_all(const StudentList *list, FILE *output);
int grade_service_query_by_id(const StudentList *list, const char *id);
int grade_service_query_by_name(const StudentList *list, const char *name, int result_indexes[], int max_results);

#endif
