#include "planner/planner.h"

#include <stddef.h>
#include <string.h>
#include <stdlib.h>

/* TODO: Fix some bugs regarding the optionals */

PlannerResult planner_add_task(Planner *planner,
                               const char *identifier,
                               int due_date,
                               const char *label) {
    /* TODO: allocate and insert a new owned task in the required order. */
    if (!identifier || !label) return PLANNER_INVALID_DATA;
    Task* new_task = malloc(sizeof(Task));
    if (!new_task) return PLANNER_NO_MEMORY;
    strcpy(new_task->identifier, identifier);
    new_task->due_date = due_date;
    char *task_label = malloc((strlen(label) + 1) * sizeof(char));
    if (!task_label) {
        free(new_task);
        return PLANNER_NO_MEMORY;
    }

    strcpy(task_label, label);
    new_task->label = task_label;

    if (planner->pending_task_count == 0) {
        new_task->next = NULL;
        planner->pending_task_count++;
        planner->pending_tasks = new_task;
        return PLANNER_OK;
    }

    else {
        Task* curr_task = planner->pending_tasks;

        for (int i = 0; i < planner->pending_task_count; i++) {
            if (strcmp(new_task->identifier, curr_task->identifier) == 0) {
                free(new_task->label);
                new_task->label = NULL;
                free(new_task);
                new_task = NULL;
                return PLANNER_DUPLICATE;
            }
            curr_task = curr_task->next;
        }

        curr_task = planner->pending_tasks;
        if (new_task->due_date < curr_task->due_date || (new_task->due_date == curr_task->due_date && strcmp(new_task->identifier, curr_task->identifier) < 0)) {
            new_task->next = curr_task;
            planner->pending_task_count++;
            planner->pending_tasks = new_task;
            return PLANNER_OK;
        }
        else {
            Task* next_task = curr_task;
            for (int i = 0; i < planner->pending_task_count - 1; i++) {
                next_task = curr_task->next;
                if (new_task->due_date < next_task->due_date || (new_task->due_date == next_task->due_date && strcmp(new_task->identifier, next_task->identifier) < 0)) {
                    new_task->next = next_task;
                    planner->pending_task_count++;
                    curr_task->next = new_task;
                    return PLANNER_OK;
                }
                curr_task = next_task;
            }
            if (next_task->next == NULL) {
                new_task->next = NULL;
                next_task->next = new_task;
                planner->pending_task_count++;
                return PLANNER_OK;
            }
            if (next_task->next == planner->pending_tasks) {
                new_task->next = planner->pending_tasks;
                next_task->next = new_task;
                planner->pending_task_count++;
                return PLANNER_OK;
            }
        }
    }
    return PLANNER_NO_MEMORY;
}

const Task *planner_find_task(const Planner *planner, const char *identifier) {
    /* TODO: search the pending list for the exact identifier. */
    Task* curr_task = planner->pending_tasks;

    for (int i = 0; i < planner->pending_task_count; i++) {
        if (strcmp(identifier, curr_task->identifier) == 0) {
            return curr_task;
        }
        curr_task = curr_task->next;
    }
    return NULL;
}

PlannerResult planner_remove_task(Planner *planner, const char *identifier) {
    /* TODO: unlink and release the matching pending task. */
    Task* task_to_remove = planner_find_task(planner, identifier);
    if (!task_to_remove) {
        return PLANNER_NOT_FOUND;
    }

    Task* curr_task = planner->pending_tasks;
    if (strcmp(curr_task->identifier, identifier) == 0) {
        planner->pending_tasks = curr_task->next;
        free(curr_task->label);
        curr_task->label = NULL;
        free(curr_task);
        curr_task = NULL;
        planner->pending_task_count--;
        return PLANNER_OK;
    }

    for (int i = 0; i < planner->pending_task_count; i++) {
        if (strcmp(curr_task->next->identifier, identifier) == 0) {
            curr_task->next = task_to_remove->next;
            free(task_to_remove->label);
            task_to_remove->label = NULL;
            free(task_to_remove);
            task_to_remove = NULL;
            planner->pending_task_count--;
            return PLANNER_OK;
        }
        if (curr_task->next) curr_task = curr_task->next;
    }

    return PLANNER_NOT_FOUND;

}

PlannerResult planner_complete_task(Planner *planner, const char *identifier) {
    /* OPTIONAL TODO: move the matching task to the completion history. */
    Task* completed_task = planner_find_task(planner, identifier);
    if (!completed_task) {
        return PLANNER_NOT_FOUND;
    }
    completed_task->next = planner->completed_tasks;
    planner->completed_tasks = completed_task;

    planner_remove_task(planner, identifier);



    return PLANNER_OK;
}

PlannerResult planner_undo_completion(Planner *planner) {
    /* OPTIONAL TODO: restore the most recently completed task. */
    if (!planner->completed_tasks) return PLANNER_NO_HISTORY;
    Task* task = planner->completed_tasks;
    planner->completed_tasks = task->next;
    if (planner_add_task(planner, task->identifier, task->due_date, task->label) == PLANNER_OK) {
        free(task->label);
        task->label = NULL;
        free(task);
        task = NULL;
        return PLANNER_OK;
    }
    else {
        return PLANNER_DUPLICATE;
    }

}

void planner_destroy(Planner *planner) {
    /* TODO: release pending tasks and any optional completion history. */

    for (int i = 0; i < planner->pending_task_count; i++) {
        Task* curr_task = planner->pending_tasks;
        if (curr_task->next == NULL) {
            free(curr_task->label);
            curr_task->label = NULL;
            free(curr_task);
            curr_task = NULL;
        }
        else {
            free(curr_task->label);
            curr_task->label = NULL;
            planner->pending_tasks = curr_task->next;
            free(curr_task);
            curr_task = NULL;
        }
    }

    Task* next_completed = planner->completed_tasks;
    while (planner->completed_tasks) {
        if (next_completed->next == NULL) {
            free(next_completed->label);
            next_completed->label = NULL;
            free(next_completed);
            next_completed = NULL;
        }
        else {
            next_completed = next_completed->next;
        }
    }

    planner->pending_task_count = 0;
    planner->pending_tasks = NULL;
    planner->completed_tasks = NULL;
}
