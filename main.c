#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Task {
    int id;
    char title[64];
    int done;
    struct Task *next;
} Task;

typedef struct {
    Task *head;
    int count;
} TaskList;

TaskList *tasklist_create(void) {
    TaskList *list = malloc(sizeof(TaskList));
    if (!list) {
        fprintf(stderr, "内存分配失败\n");
        exit(EXIT_FAILURE);
    }
    list->head = NULL;
    list->count = 0;
    return list;
}

void tasklist_add(TaskList *list, const char *title) {
    Task *task = malloc(sizeof(Task));
    if (!task) {
        fprintf(stderr, "内存分配失败\n");
        return;
    }
    task->id = ++list->count;
    strncpy(task->title, title, sizeof(task->title) - 1);
    task->title[sizeof(task->title) - 1] = '\0';
    task->done = 0;
    task->next = list->head;
    list->head = task;
}

int tasklist_toggle(TaskList *list, int id) {
    for (Task *t = list->head; t; t = t->next) {
        if (t->id == id) {
            t->done = !t->done;
            return 1;
        }
    }
    return 0;
}

int tasklist_remove(TaskList *list, int id) {
    Task **pp = &list->head;
    while (*pp) {
        if ((*pp)->id == id) {
            Task *tmp = *pp;
            *pp = tmp->next;
            free(tmp);
            return 1;
        }
        pp = &(*pp)->next;
    }
    return 0;
}

void tasklist_print(const TaskList *list) {
    printf("\n===== 任务列表 =====\n");
    if (!list->head) {
        printf("  (空)\n");
        printf("====================\n\n");
        return;
    }
    for (const Task *t = list->head; t; t = t->next) {
        printf("  [%s] #%d %s\n", t->done ? "✔" : " ", t->id, t->title);
    }
    printf("====================\n\n");
}

void tasklist_free(TaskList *list) {
    Task *t = list->head;
    while (t) {
        Task *next = t->next;
        free(t);
        t = next;
    }
    free(list);
}

void print_menu(void) {
    printf("1. 添加任务\n");
    printf("2. 完成/撤销任务\n");
    printf("3. 删除任务\n");
    printf("4. 查看任务\n");
    printf("0. 退出\n");
    printf("请选择: ");
}

int main(void) {
    TaskList *list = tasklist_create();

    printf("=== 待办事项管理器 ===\n\n");

    int running = 1;
    while (running) {
        print_menu();

        int choice;
        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            printf("无效输入，请重试。\n\n");
            continue;
        }
        while (getchar() != '\n');

        switch (choice) {
        case 1: {
            char title[64];
            printf("输入任务标题: ");
            if (!fgets(title, sizeof(title), stdin)) break;
            title[strcspn(title, "\n")] = '\0';
            if (strlen(title) == 0) {
                printf("标题不能为空。\n\n");
                break;
            }
            tasklist_add(list, title);
            printf("已添加任务 #%d。\n\n", list->count);
            break;
        }
        case 2: {
            int id;
            printf("输入任务编号: ");
            if (scanf("%d", &id) != 1) {
                while (getchar() != '\n');
                printf("无效输入。\n\n");
                break;
            }
            if (tasklist_toggle(list, id))
                printf("已切换任务 #%d 的状态。\n\n", id);
            else
                printf("未找到任务 #%d。\n\n", id);
            break;
        }
        case 3: {
            int id;
            printf("输入任务编号: ");
            if (scanf("%d", &id) != 1) {
                while (getchar() != '\n');
                printf("无效输入。\n\n");
                break;
            }
            if (tasklist_remove(list, id))
                printf("已删除任务 #%d。\n\n", id);
            else
                printf("未找到任务 #%d。\n\n", id);
            break;
        }
        case 4:
            tasklist_print(list);
            break;
        case 0:
            running = 0;
            break;
        default:
            printf("无效选择，请重试。\n\n");
        }
    }

    tasklist_free(list);
    printf("再见！\n");
    return 0;
}
