#ifndef TEACHING_SERVICE_H
#define TEACHING_SERVICE_H

#include <stdio.h>

#include "course_graph.h"

#define MAX_SEMESTERS 12
#define MAX_COURSES_PER_SEMESTER 100

#define STRATEGY_BALANCED 1
#define STRATEGY_FRONT_LOADED 2

typedef struct {
    int course_indexes[MAX_COURSES_PER_SEMESTER];
    int course_count;
    int total_credit;
} SemesterPlan;

typedef struct {
    SemesterPlan semesters[MAX_SEMESTERS];
    int semester_count;
    int credit_limit;
} TeachingPlan;

void teaching_service_init_plan(TeachingPlan *plan, int semester_count, int credit_limit);
int teaching_service_load_from_file(CourseGraph *graph, int *semester_count, int *credit_limit, const char *file_name);
int teaching_service_build_plan(const CourseGraph *graph, int semester_count, int credit_limit, int strategy, TeachingPlan *plan);
int teaching_service_save_plan(const CourseGraph *graph, const TeachingPlan *plan, const char *file_name);
void teaching_service_print_plan(const CourseGraph *graph, const TeachingPlan *plan, FILE *output);

#endif
