#include <assert.h>
#include <stdio.h>

#include "teaching_service.h"

static void test_topological_sort(void)
{
    CourseGraph graph;
    int order[MAX_COURSES];

    course_graph_init(&graph);
    assert(course_graph_add_course(&graph, "C01", 3));
    assert(course_graph_add_course(&graph, "C02", 4));
    assert(course_graph_add_course(&graph, "C03", 2));
    assert(course_graph_add_edge(&graph, "C01", "C02"));
    assert(course_graph_add_edge(&graph, "C02", "C03"));
    assert(course_graph_topological_sort(&graph, order));
    assert(order[0] == course_graph_find_course(&graph, "C01"));
}

static void test_cycle_detection(void)
{
    CourseGraph graph;
    int order[MAX_COURSES];

    course_graph_init(&graph);
    assert(course_graph_add_course(&graph, "C01", 3));
    assert(course_graph_add_course(&graph, "C02", 4));
    assert(course_graph_add_edge(&graph, "C01", "C02"));
    assert(course_graph_add_edge(&graph, "C02", "C01"));
    assert(!course_graph_topological_sort(&graph, order));
}

static void test_build_plan(void)
{
    CourseGraph graph;
    TeachingPlan plan;

    course_graph_init(&graph);
    assert(course_graph_add_course(&graph, "C01", 3));
    assert(course_graph_add_course(&graph, "C02", 3));
    assert(course_graph_add_course(&graph, "C03", 3));
    assert(course_graph_add_edge(&graph, "C01", "C03"));
    assert(teaching_service_build_plan(&graph, 2, 6, STRATEGY_FRONT_LOADED, &plan));
    assert(plan.semesters[0].total_credit <= 6);
    assert(plan.semesters[1].total_credit <= 6);
}

int main(void)
{
    test_topological_sort();
    test_cycle_detection();
    test_build_plan();
    printf("teaching unit tests passed\n");
    return 0;
}
