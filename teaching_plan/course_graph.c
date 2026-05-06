#include "course_graph.h"

#include <string.h>

void course_graph_init(CourseGraph *graph)
{
    int i;

    if (graph == 0) {
        return;
    }

    graph->course_count = 0;
    for (i = 0; i < MAX_COURSES; i++) {
        graph->edges[i].count = 0;
        graph->indegrees[i] = 0;
    }
}

int course_graph_find_course(const CourseGraph *graph, const char *course_id)
{
    int i;

    if (graph == 0 || course_id == 0) {
        return -1;
    }

    for (i = 0; i < graph->course_count; i++) {
        if (strcmp(graph->courses[i].id, course_id) == 0) {
            return i;
        }
    }

    return -1;
}

int course_graph_add_course(CourseGraph *graph, const char *course_id, int credit)
{
    int index;

    if (graph == 0 || course_id == 0 || credit <= 0) {
        return 0;
    }
    if (graph->course_count >= MAX_COURSES) {
        return 0;
    }

    index = course_graph_find_course(graph, course_id);
    if (index >= 0) {
        graph->courses[index].credit = credit;
        return 1;
    }

    strncpy(graph->courses[graph->course_count].id, course_id, MAX_COURSE_ID_LEN - 1);
    graph->courses[graph->course_count].id[MAX_COURSE_ID_LEN - 1] = '\0';
    graph->courses[graph->course_count].credit = credit;
    graph->edges[graph->course_count].count = 0;
    graph->indegrees[graph->course_count] = 0;
    graph->course_count++;
    return 1;
}

int course_graph_add_edge(CourseGraph *graph, const char *pre_course_id, const char *next_course_id)
{
    int pre_index;
    int next_index;
    int i;

    if (graph == 0 || pre_course_id == 0 || next_course_id == 0) {
        return 0;
    }

    pre_index = course_graph_find_course(graph, pre_course_id);
    next_index = course_graph_find_course(graph, next_course_id);
    if (pre_index < 0 || next_index < 0 || pre_index == next_index) {
        return 0;
    }
    if (graph->edges[pre_index].count >= MAX_ADJACENT) {
        return 0;
    }

    for (i = 0; i < graph->edges[pre_index].count; i++) {
        if (graph->edges[pre_index].to_indexes[i] == next_index) {
            return 1;
        }
    }

    graph->edges[pre_index].to_indexes[graph->edges[pre_index].count] = next_index;
    graph->edges[pre_index].count++;
    graph->indegrees[next_index]++;
    return 1;
}

int course_graph_get_indegrees(const CourseGraph *graph, int indegrees[])
{
    int i;

    if (graph == 0 || indegrees == 0) {
        return 0;
    }

    for (i = 0; i < graph->course_count; i++) {
        indegrees[i] = graph->indegrees[i];
    }
    return 1;
}

int course_graph_topological_sort(const CourseGraph *graph, int order[])
{
    int indegrees[MAX_COURSES];
    int queue[MAX_COURSES];
    int front = 0;
    int rear = 0;
    int order_count = 0;
    int i;

    if (graph == 0 || order == 0) {
        return 0;
    }

    course_graph_get_indegrees(graph, indegrees);
    for (i = 0; i < graph->course_count; i++) {
        if (indegrees[i] == 0) {
            queue[rear++] = i;
        }
    }

    while (front < rear) {
        int course_index = queue[front++];
        int j;
        order[order_count++] = course_index;
        for (j = 0; j < graph->edges[course_index].count; j++) {
            int next_index = graph->edges[course_index].to_indexes[j];
            indegrees[next_index]--;
            if (indegrees[next_index] == 0) {
                queue[rear++] = next_index;
            }
        }
    }

    return order_count == graph->course_count;
}
