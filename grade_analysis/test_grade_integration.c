#include <assert.h>
#include <stdio.h>

#include "grade_service.h"

int main(void)
{
    StudentList student_list;
    CourseStats stats;

    student_list_init(&student_list);
    assert(grade_service_load_from_file(&student_list, "sample_grade_input.dat"));
    assert(student_list_size(&student_list) == 5);

    grade_service_sort_by_average(&student_list, 1);
    assert(grade_service_save_students(&student_list, "sample_grade_output.txt"));

    assert(grade_service_get_course_stats(&student_list, 0, &stats));
    assert(stats.highest_score >= stats.lowest_score);

    printf("grade integration tests passed\n");
    return 0;
}
