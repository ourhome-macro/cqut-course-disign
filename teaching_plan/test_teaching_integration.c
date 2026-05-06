#include <assert.h>
#include <stdio.h>

#include "teaching_service.h"

int main(void)
{
    CourseGraph graph;
    TeachingPlan plan;
    int semester_count;
    int credit_limit;

    course_graph_init(&graph);
    assert(teaching_service_load_from_file(&graph, &semester_count, &credit_limit, "sample_courses.dat"));
    assert(teaching_service_build_plan(&graph, semester_count, credit_limit, STRATEGY_BALANCED, &plan));
    assert(teaching_service_save_plan(&graph, &plan, "sample_plan.txt"));
    printf("teaching integration tests passed\n");
    return 0;
}
