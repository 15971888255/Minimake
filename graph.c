#include "common.h"

// 在图中查找或创建节点
int find_or_create_node(GraphNode graph[], int *graph_size, const char* filename, int is_target) 
{
// 先查找是否已存在
    for (int i = 0; i < *graph_size; i++) 
    {
        if (strcmp(graph[i].filename, filename) == 0) 
        {
            return i; // 返回节点索引
        }
    }
    
// 创建新节点
    //节点数量过多
    if (*graph_size >= MAX_GRAPH_NODES) 
    {
        printf("Error: Too many graph nodes\n");
        return -1;
    }
    
    int index = *graph_size;            //设置新节点索引位于当前图最大处
    GraphNode *node = &graph[index];
    
    //创建并初始化节点
    strncpy(node->filename, filename, MAX_FILENAME - 1);
    node->is_target = is_target;
    node->visited = 0;
    node->in_degree = 0;
    node->index = index;
    node->edge_count = 0;
    node->max_edges = 10;
    node->should_build = 0;
    
    // 分配边列表空间
    node->edges = malloc(node->max_edges * sizeof(GraphNode*));
    if (!node->edges) 
    {
        printf("Error: Memory allocation failed\n");
        return -1;
    }
    
    (*graph_size)++;
    return index;
}

//
int build_dependency_graph(RULE rules[], int rule_count, GraphNode graph[], int *graph_size) 
{
    *graph_size = 0;
    
    printf("=== 开始构建依赖图 ===\n");
    
    // 第一步：创建所有节点
    for (int i = 0; i < rule_count; i++) 
    {
        // 创建目标节点
        int target_index = find_or_create_node(graph, graph_size, rules[i].target, 1);
        if (target_index == -1) return 1;
        
        printf("创建目标节点: %s (索引: %d)\n", rules[i].target, target_index);
        
        // 创建依赖节点
        for (int j = 0; j < rules[i].dep_count; j++) 
        {
            const char* dep = rules[i].dependence[j];
            
            // 检查依赖是文件还是其他目标
            int is_dep_target = 0;
            for (int k = 0; k < rule_count; k++) 
            {
                if (strcmp(rules[k].target, dep) == 0) 
                {
                    is_dep_target = 1;
                    break;
                }
            }
            
            int dep_index = find_or_create_node(graph, graph_size, dep, is_dep_target);
            if (dep_index == -1) return 1;
            
            printf("创建依赖节点: %s (索引: %d, 类型: %s)\n", 
                   dep, dep_index, is_dep_target ? "目标" : "文件");
        }
    }
    
    // 第二步：建立边关系（依赖关系）
    for (int i = 0; i < rule_count; i++) {
        // 找到目标节点
        int target_index = -1;
        for (int j = 0; j < *graph_size; j++) {
            if (strcmp(graph[j].filename, rules[i].target) == 0 && graph[j].is_target) {
                target_index = j;
                break;
            }
        }
        
        if (target_index == -1) continue;
        
        // 为每个依赖建立指向目标的边
        for (int j = 0; j < rules[i].dep_count; j++) {
            const char* dep = rules[i].dependence[j];
            
            // 找到依赖节点
            int dep_index = -1;
            for (int k = 0; k < *graph_size; k++) {
                if (strcmp(graph[k].filename, dep) == 0) {
                    dep_index = k;
                    break;
                }
            }
            
            if (dep_index == -1) continue;
            
            // 添加边：依赖 -> 目标
            GraphNode* dep_node = &graph[dep_index];
            if (dep_node->edge_count >= dep_node->max_edges) {
                // 扩容
                dep_node->max_edges *= 2;
                dep_node->edges = realloc(dep_node->edges, dep_node->max_edges * sizeof(GraphNode*));
            }
            
            dep_node->edges[dep_node->edge_count] = &graph[target_index];
            dep_node->edge_count++;
            
            // 目标节点的入度增加
            graph[target_index].in_degree++;
            
            printf("建立边: %s -> %s (目标入度: %d)\n", 
                   dep, rules[i].target, graph[target_index].in_degree);
        }
    }
    
    printf("=== 依赖图构建完成，共 %d 个节点 ===\n", *graph_size);
    return 0;
}

// 拓扑排序（Kahn算法）
int topological_sort(GraphNode graph[], int graph_size, int order[]) 
{
    printf("=== 开始拓扑排序 ===\n");
    
    int order_index = 0;
    
    // 初始化入度数组（备份)
    int* in_degree = malloc(graph_size * sizeof(int));      //动态分配入度数组的内存
    for (int i = 0; i < graph_size; i++) 
    {
        in_degree[i] = graph[i].in_degree;
        printf("节点 %s 的初始入度: %d\n", graph[i].filename, in_degree[i]);
    }
    
    // 简单队列（用于存储入度为0的节点）
    int queue[MAX_GRAPH_NODES];
    int front = 0, rear = 0;//front指向队列头，rear指向队列尾
    
    // 将入度为0的节点加入队列
    for (int i = 0; i < graph_size; i++) 
    {
        if (in_degree[i] == 0) 
        {
            queue[rear++] = i;
            printf("入队: %s (入度: 0)\n", graph[i].filename);
        }
    }
    
    while (front < rear) //即队列不为空
    {
        int current = queue[front++];
        order[order_index++] = current;
        
        printf("\n处理节点: %s\n", graph[current].filename);
        
        // 减少所有邻居节点的入度
        GraphNode* node = &graph[current];
        for (int i = 0; i < node->edge_count; i++) 
        {
            GraphNode* neighbor = node->edges[i];
            int neighbor_index = neighbor->index;
            
            in_degree[neighbor_index]--;
            printf("  减少 %s 的入度 -> %d\n", neighbor->filename, in_degree[neighbor_index]);
            
            if (in_degree[neighbor_index] == 0) 
            {
                queue[rear++] = neighbor_index;
                printf("  入队: %s (入度变为0)\n", neighbor->filename);
            }
        }
    }
    
    free(in_degree);
    
    // 检查是否存在循环依赖
    if (order_index < graph_size) 
    {
        printf("Error: 检测到循环依赖！\n");
        return -1;
    }
    
    printf("=== 拓扑排序完成，顺序如下 ===\n");
    for (int i = 0; i < order_index; i++) 
    {
        printf("%d. %s\n", i + 1, graph[order[i]].filename);
    }
    
    return order_index;
}

// 检查是否需要重新构建(通过文件修改时间判断)
int should_rebuild(const char* target_file, const char* dep_file) 
{
    struct stat target_stat, dep_stat;//两个文件状态结构体，分别储存目标和依赖文件的信息
    
    // 如果目标文件不存在，需要构建
    if (stat(target_file, &target_stat) != 0) //stat函数成功返回0，失败返回-1
    {
        return 1;
    }
    
    // 如果依赖文件不存在
    if (stat(dep_file, &dep_stat) != 0) 
    {
        return 0;
    }
    
    // 比较修改时间
    if (difftime(dep_stat.st_mtime, target_stat.st_mtime) > 0) {
        return 1; // 依赖比目标新，需要重建
    }
    
    return 0; // 不需要重建
}

// 查找目标对应的规则
int find_rule_by_target(RULE rules[], int rule_count, const char* target) 
{
    for (int i = 0; i < rule_count; i++) 
    {
        if (strcmp(rules[i].target, target) == 0) 
        {
            return i;
        }
    }
    return -1;
}

// 执行构建
int execute_build(RULE rules[], int rule_count, const char* target) 
{
    int rule_index = find_rule_by_target(rules, rule_count, target);
    if (rule_index == -1) 
    {
        printf("Error: 目标 '%s' 未找到\n", target);
        return 1;
    }
    
    RULE* rule = &rules[rule_index];
    
    printf("构建目标: %s\n", target);
    
    // 检查是否需要构建
    int need_build = 0;
    
    // 如果目标文件不存在，需要构建
    if (!file_exists(target)) 
    {
        need_build = 1;
        printf("目标文件不存在，需要构建\n");
    } 
    else 
    {
        // 检查依赖是否比目标新
        for (int i = 0; i < rule->dep_count; i++) 
        {
            if (should_rebuild(target, rule->dependence[i])) 
            {
                need_build = 1;
                printf("依赖 %s 比目标新，需要重新构建\n", rule->dependence[i]);
                break;
            }
        }
    }
    
    if (!need_build) 
    {
        printf("目标 %s 是最新的，跳过构建\n", target);
        return 0;
    }
    
    // 执行命令
    for (int i = 0; i < rule->cmd_count; i++) 
    {
        printf("执行命令: %s\n", rule->command[i]);
        int result = system(rule->command[i]);
        if (result != 0) 
        {
            printf("Error: 命令执行失败，代码: %d\n", result);
            return 1;
        }
    }
    
    printf("目标 %s 构建完成\n", target);
    return 0;
}

// 标记需要构建的节点（从目标节点开始反向遍历依赖链）
void mark_nodes_to_build(GraphNode graph[], int graph_size, const char* target) {
    // 首先找到目标节点
    int target_index = -1;
    for (int i = 0; i < graph_size; i++) {
        if (strcmp(graph[i].filename, target) == 0 && graph[i].is_target) {
            target_index = i;
            break;
        }
    }
    
    if (target_index == -1) {
        printf("警告: 未找到目标 '%s'\n", target);
        return;
    }
    
    // 使用栈进行深度优先搜索
    int stack[MAX_GRAPH_NODES];
    int top = 0;
    stack[top++] = target_index;
    graph[target_index].should_build = 1;
    
    while (top > 0) {
        int current = stack[--top];
        
        // 遍历所有节点，查找指向当前节点的边
        for (int i = 0; i < graph_size; i++) {
            // 跳过已经标记的节点，避免重复处理
            if (graph[i].should_build) continue;
            
            for (int j = 0; j < graph[i].edge_count; j++) {
                if (graph[i].edges[j] == &graph[current]) {
                    // 找到依赖节点，标记为需要构建
                    graph[i].should_build = 1;
                    // 检查栈是否已满
                    if (top >= MAX_GRAPH_NODES) {
                        printf("错误: 图节点过多，超出栈容量\n");
                        return;
                    }
                    stack[top++] = i;
                    break;
                }
            }
        }
    }
}
