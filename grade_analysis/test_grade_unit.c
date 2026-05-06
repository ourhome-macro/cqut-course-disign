#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "grade_service.h"

static void prepare_list(StudentList *student_list)
{
    char course_names[MAX_COURSES][MAX_COURSE_NAME_LEN] = {"math", "english", "computer"};
    Student student;

    student_list_init(student_list);
    assert(student_list_set_courses(student_list, 3, course_names));

    memset(&student, 0, sizeof(Student));
    strcpy(student.id, "001");
    strcpy(student.name, "Wang");
    student.scores[0] = 78;
    student.scores[1] = 77;
    student.scores[2] = 90;
    assert(grade_service_add_student(student_list, &student));

    memset(&student, 0, sizeof(Student));
    strcpy(student.id, "002");
    strcpy(student.name, "Zhang");
    student.scores[0] = 89;
    student.scores[1] = 67;
    student.scores[2] = 88;
    assert(grade_service_add_student(student_list, &student));

    memset(&student, 0, sizeof(Student));
    strcpy(student.id, "003");
    strcpy(student.name, "Li");
    student.scores[0] = 56;
    student.scores[1] = 66;
    student.scores[2] = 78;
    assert(grade_service_add_student(student_list, &student));
}

static void test_sort_by_course(void)
{
    StudentList student_list;
    prepare_list(&student_list);
    grade_service_sort_by_course(&student_list, 0, 1);
    assert(strcmp(student_list_get_const(&student_list, 0)->id, "002") == 0);
    assert(strcmp(student_list_get_const(&student_list, 2)->id, "003") == 0);
}

static void test_stats(void)
{
    StudentList student_list;
    CourseStats stats;

    prepare_list(&student_list);
    assert(grade_service_get_course_stats(&student_list, 0, &stats));
    assert(stats.highest_score == 89);
    assert(stats.lowest_score == 56);
    assert(stats.fail_count == 1);
    assert(stats.range_70_79_count == 1);
    assert(stats.range_80_89_count == 1);
}

static void test_query(void)
{
    StudentList student_list;
    int result_indexes[MAX_STUDENTS];
    prepare_list(&student_list);
    assert(grade_service_query_by_id(&student_list, "002") == 1);
    assert(grade_service_query_by_name(&student_list, "Li", result_indexes, MAX_STUDENTS) == 1);
    assert(result_indexes[0] == 2);
}

int main(void)
{
    test_sort_by_course();
    test_stats();
    test_query();
    printf("grade unit tests passed\n");
    return 0;
}
