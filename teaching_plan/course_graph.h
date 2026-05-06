#ifndef COURSE_GRAPH_H
#define COURSE_GRAPH_H

#define MAX_COURSES 100
#define MAX_COURSE_ID_LEN 16
#define MAX_ADJACENT 100

typedef struct {
    char id[MAX_COURSE_ID_LEN];
    int credit;
} Course;

typedef struct {
    int to_indexes[MAX_ADJACENT];
    int count;
} EdgeList;

typedef struct {
    Course courses[MAX_COURSES];
    EdgeList edges[MAX_COURSES];
    int indegrees[MAX_COURSES];
    int course_count;
} CourseGraph;

void course_graph_init(CourseGraph *graph);
int course_graph_add_course(CourseGraph *graph, const char *course_id, int credit);
int course_graph_add_edge(CourseGraph *graph, const char *pre_course_id, const char *next_course_id);
int course_graph_find_course(const CourseGraph *graph, const char *course_id);
int course_graph_get_indegrees(const CourseGraph *graph, int indegrees[]);
int course_graph_topological_sort(const CourseGraph *graph, int order[]);

#endif
