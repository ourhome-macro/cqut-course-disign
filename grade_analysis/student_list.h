#ifndef STUDENT_LIST_H
#define STUDENT_LIST_H

#define MAX_STUDENTS 200
#define MAX_COURSES 10
#define MAX_ID_LEN 16
#define MAX_NAME_LEN 32
#define MAX_COURSE_NAME_LEN 32

typedef struct {
    char id[MAX_ID_LEN];
    char name[MAX_NAME_LEN];
    int scores[MAX_COURSES];
    double average;
} Student;

typedef struct {
    Student students[MAX_STUDENTS];
    int size;
    int course_count;
    char course_names[MAX_COURSES][MAX_COURSE_NAME_LEN];
} StudentList;

void student_list_init(StudentList *list);
void student_list_clear(StudentList *list);
int student_list_set_courses(StudentList *list, int course_count, const char course_names[][MAX_COURSE_NAME_LEN]);
int student_list_add(StudentList *list, const Student *student);
int student_list_size(const StudentList *list);
Student *student_list_get(StudentList *list, int index);
const Student *student_list_get_const(const StudentList *list, int index);
void student_list_swap(StudentList *list, int first_index, int second_index);
int student_list_find_by_id(const StudentList *list, const char *id);
int student_list_find_by_name(const StudentList *list, const char *name, int result_indexes[], int max_results);

#endif
