#ifndef COMMON_H
#define COMMON_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <time.h>

#define MAX_TARGETS         10
#define MAX_DEPENDENCIES    10
#define MAX_COMMANDS        10
#define MAX_FILENAME        32
#define MAX_LINE_LENGTH     64
#define MAX_RULES           10
#define MAX_GRAPH_NODES     50

typedef struct GraphNode {
    char filename[MAX_FILENAME];
    int is_target;
    int visited;
    int in_degree;
    int index;
    struct GraphNode** edges;
    int edge_count;
    int max_edges;
    int should_build;
} GraphNode;

typedef struct RULE {
    char target[MAX_FILENAME];
    char dependence[MAX_DEPENDENCIES][MAX_FILENAME];
    char command[MAX_COMMANDS][MAX_LINE_LENGTH];
    int dep_count;
    int cmd_count;
    int line_num;
} RULE;

void print_help();
int preprocess();
int syntax_check();
int parse_rules(RULE rules[], int *rule_count);
int check_duplicates(RULE rules[], int rule_count);
int file_exists(const char* filename);  // 添加这个声明！
int is_target(RULE rules[], int rule_count, const char* name);
int validate_dependencies(RULE rules[], int rule_count);

int build_dependency_graph(RULE rules[], int rule_count, GraphNode graph[], int *graph_size);
int topological_sort(GraphNode graph[], int graph_size, int order[]);
int find_or_create_node(GraphNode graph[], int *graph_size, const char* filename, int is_target);
int should_rebuild(const char* target_file, const char* dep_file);
int execute_build(RULE rules[], int rule_count, const char* target);
int find_rule_by_target(RULE rules[], int rule_count, const char* target);
void mark_nodes_to_build(GraphNode graph[], int graph_size, const char* target);

#endif