#include <stdio.h>

#include "teaching_service.h"

static void print_menu(void)
{
    printf("\n==== Teaching Plan System ====\n");
    printf("1. Load courses from file\n");
    printf("2. Build balanced plan\n");
    printf("3. Build front-loaded plan\n");
    printf("4. Show current plan\n");
    printf("5. Save current plan\n");
    printf("0. Exit\n");
    printf("Choose: ");
}

static int build_and_show_plan(const CourseGraph *graph, int semester_count, int credit_limit, int strategy, TeachingPlan *plan)
{
    if (graph->course_count == 0) {
        printf("No course data loaded.\n");
        return 0;
    }
    if (!teaching_service_build_plan(graph, semester_count, credit_limit, strategy, plan)) {
        printf("No feasible teaching plan. Please check prerequisites or credit limit.\n");
        return 0;
    }
    teaching_service_print_plan(graph, plan, stdout);
    return 1;
}

int main(void)
{
    CourseGraph graph;
    TeachingPlan plan;
    int semester_count = 0;
    int credit_limit = 0;
    int has_plan = 0;
    int choice;
    char file_name[128];

    course_graph_init(&graph);
    teaching_service_init_plan(&plan, 0, 0);

    while (1) {
        print_menu();
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input.\n");
            return 0;
        }
        if (choice == 0) {
            break;
        }

        switch (choice) {
        case 1:
            printf("Input file name: ");
            scanf("%127s", file_name);
            if (teaching_service_load_from_file(&graph, &semester_count, &credit_limit, file_name)) {
                has_plan = 0;
                printf("Loaded %d courses.\n", graph.course_count);
            } else {
                printf("Load failed.\n");
            }
            break;
        case 2:
            has_plan = build_and_show_plan(&graph, semester_count, credit_limit, STRATEGY_BALANCED, &plan);
            break;
        case 3:
            has_plan = build_and_show_plan(&graph, semester_count, credit_limit, STRATEGY_FRONT_LOADED, &plan);
            break;
        case 4:
            if (has_plan) {
                teaching_service_print_plan(&graph, &plan, stdout);
            } else {
                printf("No plan built.\n");
            }
            break;
        case 5:
            if (!has_plan) {
                printf("No plan built.\n");
                break;
            }
            printf("Output file name: ");
            scanf("%127s", file_name);
            printf(teaching_service_save_plan(&graph, &plan, file_name) ? "Saved.\n" : "Save failed.\n");
            break;
        default:
            printf("Unknown choice.\n");
            break;
        }
    }

    return 0;
}
