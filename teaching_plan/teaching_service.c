#include "teaching_service.h"

#include <string.h>

void teaching_service_init_plan(TeachingPlan *plan, int semester_count, int credit_limit)
{
    int i;

    if (plan == 0) {
        return;
    }

    plan->semester_count = semester_count;
    plan->credit_limit = credit_limit;
    for (i = 0; i < MAX_SEMESTERS; i++) {
        plan->semesters[i].course_count = 0;
        plan->semesters[i].total_credit = 0;
    }
}

int teaching_service_load_from_file(CourseGraph *graph, int *semester_count, int *credit_limit, const char *file_name)
{
    FILE *file;
    int course_count;
    int i;

    if (graph == 0 || semester_count == 0 || credit_limit == 0 || file_name == 0) {
        return 0;
    }

    file = fopen(file_name, "r");
    if (file == 0) {
        return 0;
    }

    if (fscanf(file, "%d %d %d", semester_count, credit_limit, &course_count) != 3) {
        fclose(file);
        return 0;
    }
    if (*semester_count <= 0 || *semester_count > MAX_SEMESTERS || *credit_limit <= 0 || course_count <= 0 || course_count > MAX_COURSES) {
        fclose(file);
        return 0;
    }

    course_graph_init(graph);
    for (i = 0; i < course_count; i++) {
        char course_id[MAX_COURSE_ID_LEN];
        int credit;
        int pre_count;
        int j;
        if (fscanf(file, "%15s %d %d", course_id, &credit, &pre_count) != 3) {
            fclose(file);
            return 0;
        }
        if (!course_graph_add_course(graph, course_id, credit)) {
            fclose(file);
            return 0;
        }
        for (j = 0; j < pre_count; j++) {
            char ignored_pre_course_id[MAX_COURSE_ID_LEN];
            if (fscanf(file, "%15s", ignored_pre_course_id) != 1) {
                fclose(file);
                return 0;
            }
        }
    }

    rewind(file);
    fscanf(file, "%d %d %d", semester_count, credit_limit, &course_count);
    for (i = 0; i < course_count; i++) {
        char course_id[MAX_COURSE_ID_LEN];
        int credit;
        int pre_count;
        int j;
        fscanf(file, "%15s %d %d", course_id, &credit, &pre_count);
        for (j = 0; j < pre_count; j++) {
            char pre_course_id[MAX_COURSE_ID_LEN];
            if (fscanf(file, "%15s", pre_course_id) != 1) {
                fclose(file);
                return 0;
            }
            if (!course_graph_add_edge(graph, pre_course_id, course_id)) {
                fclose(file);
                return 0;
            }
        }
    }

    fclose(file);
    return 1;
}

static int can_place_course(const TeachingPlan *plan, int semester_index, int credit)
{
    if (plan == 0 || semester_index < 0 || semester_index >= plan->semester_count) {
        return 0;
    }
    if (plan->semesters[semester_index].course_count >= MAX_COURSES_PER_SEMESTER) {
        return 0;
    }
    return plan->semesters[semester_index].total_credit + credit <= plan->credit_limit;
}

static int add_course_to_semester(TeachingPlan *plan, int semester_index, int course_index, int credit)
{
    SemesterPlan *semester;

    if (!can_place_course(plan, semester_index, credit)) {
        return 0;
    }

    semester = &plan->semesters[semester_index];
    semester->course_indexes[semester->course_count] = course_index;
    semester->course_count++;
    semester->total_credit += credit;
    return 1;
}

static int earliest_semester_by_prerequisites(const CourseGraph *graph, const int placed_semesters[], int course_index)
{
    int earliest_semester = 0;
    int i;

    for (i = 0; i < graph->course_count; i++) {
        int j;
        for (j = 0; j < graph->edges[i].count; j++) {
            if (graph->edges[i].to_indexes[j] == course_index && placed_semesters[i] + 1 > earliest_semester) {
                earliest_semester = placed_semesters[i] + 1;
            }
        }
    }

    return earliest_semester;
}

static void calculate_required_after_semesters(const CourseGraph *graph, const int order[], int required_after[])
{
    int i;

    for (i = 0; i < graph->course_count; i++) {
        required_after[i] = 0;
    }

    for (i = graph->course_count - 1; i >= 0; i--) {
        int course_index = order[i];
        int j;
        for (j = 0; j < graph->edges[course_index].count; j++) {
            int next_index = graph->edges[course_index].to_indexes[j];
            if (required_after[next_index] + 1 > required_after[course_index]) {
                required_after[course_index] = required_after[next_index] + 1;
            }
        }
    }
}

static int choose_semester(const TeachingPlan *plan, int start_semester, int latest_semester, int credit, int strategy)
{
    int i;
    int best_semester = -1;
    int best_credit = 0;

    if (latest_semester >= plan->semester_count) {
        latest_semester = plan->semester_count - 1;
    }

    for (i = start_semester; i <= latest_semester; i++) {
        if (!can_place_course(plan, i, credit)) {
            continue;
        }
        if (strategy == STRATEGY_FRONT_LOADED) {
            return i;
        }
        if (best_semester < 0 || plan->semesters[i].total_credit < best_credit) {
            best_semester = i;
            best_credit = plan->semesters[i].total_credit;
        }
    }

    return best_semester;
}

int teaching_service_build_plan(const CourseGraph *graph, int semester_count, int credit_limit, int strategy, TeachingPlan *plan)
{
    int order[MAX_COURSES];
    int placed_semesters[MAX_COURSES];
    int required_after[MAX_COURSES];
    int i;

    if (graph == 0 || plan == 0 || semester_count <= 0 || semester_count > MAX_SEMESTERS || credit_limit <= 0) {
        return 0;
    }
    if (strategy != STRATEGY_BALANCED && strategy != STRATEGY_FRONT_LOADED) {
        return 0;
    }
    if (!course_graph_topological_sort(graph, order)) {
        return 0;
    }

    calculate_required_after_semesters(graph, order, required_after);
    teaching_service_init_plan(plan, semester_count, credit_limit);
    for (i = 0; i < graph->course_count; i++) {
        placed_semesters[i] = -1;
    }

    for (i = 0; i < graph->course_count; i++) {
        int course_index = order[i];
        int start_semester = earliest_semester_by_prerequisites(graph, placed_semesters, course_index);
        int latest_semester = semester_count - 1 - required_after[course_index];
        int semester_index;
        if (start_semester > latest_semester) {
            return 0;
        }
        semester_index = choose_semester(plan, start_semester, latest_semester, graph->courses[course_index].credit, strategy);
        if (semester_index < 0) {
            return 0;
        }
        if (!add_course_to_semester(plan, semester_index, course_index, graph->courses[course_index].credit)) {
            return 0;
        }
        placed_semesters[course_index] = semester_index;
    }

    return 1;
}

int teaching_service_save_plan(const CourseGraph *graph, const TeachingPlan *plan, const char *file_name)
{
    FILE *file;

    if (graph == 0 || plan == 0 || file_name == 0) {
        return 0;
    }

    file = fopen(file_name, "w");
    if (file == 0) {
        return 0;
    }
    teaching_service_print_plan(graph, plan, file);
    fclose(file);
    return 1;
}

void teaching_service_print_plan(const CourseGraph *graph, const TeachingPlan *plan, FILE *output)
{
    int i;

    if (graph == 0 || plan == 0 || output == 0) {
        return;
    }

    fprintf(output, "Teaching plan: %d semesters, credit limit %d\n", plan->semester_count, plan->credit_limit);
    for (i = 0; i < plan->semester_count; i++) {
        int j;
        fprintf(output, "Semester %d, credits %d:", i + 1, plan->semesters[i].total_credit);
        if (plan->semesters[i].course_count == 0) {
            fprintf(output, " empty");
        }
        for (j = 0; j < plan->semesters[i].course_count; j++) {
            int course_index = plan->semesters[i].course_indexes[j];
            fprintf(output, " %s(%d)", graph->courses[course_index].id, graph->courses[course_index].credit);
        }
        fprintf(output, "\n");
    }
}
