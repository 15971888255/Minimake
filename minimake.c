#include "common.h"

//打印帮助信息
void print_help ()
{                    
    printf("Usage: make [options] [targets] ...\n");  // 用法：make [选项] [目标] ...
    printf("Options:\n");  // 选项：
    printf("  -b, -m                      Ignored for compatibility.\n");  // 为兼容性而忽略
    printf("  -B, --always-make           Unconditionally make all targets.\n");  // 无条件制作所有目标
    printf("  -C dir, --directory=dir     Change to directory <dir> before reading makefiles.\n");  // 在执行前先切换到 <目录>
    printf("  -d                          Print lots of debugging information.\n");  // 打印大量调试信息
    printf("  --debug[=FLAGS]             Print various types of debugging information.\n");  // 打印各种调试信息
    printf("  -e, --environment-overrides Environment variables override makefiles.\n");  // 环境变量覆盖makefile中的变量
    printf("  -E str, --eval=str          Evaluate <str> as a makefile statement.\n");  // 将 <字串> 作为makefile语句估值
    printf("  -f file, --file=file, --makefile=file Read <file> as a makefile.\n");  // 从 <文件> 中读入makefile
    printf("  -h, --help                  Print this message and exit.\n");  // 打印该消息并退出
    printf("  -i, --ignore-errors         Ignore errors from recipes.\n");  // 忽略来自命令配方的错误
    printf("  -I dir, --include-dir=dir   Search <dir> for included makefiles.\n");  // 在 <目录> 中搜索被包含的makefile
    printf("  -j [N], --jobs[=N]          Allow N jobs at once; infinite jobs with no argument.\n");  // 同时允许N个任务；无参数表明允许无限个任务
    printf("  -k, --keep-going            Keep going when some targets can't be made.\n");  // 当某些目标无法制作时仍然继续
    printf("  -l [N], --load-average[=N], --max-load[=N] Don't start multiple jobs unless load is below N.\n");  // 在系统负载高于N时不启动多任务
    printf("  -L, --check-symlink-times   Use the latest mtime between symlinks and targets.\n");  // 使用软链接及软链接目标中修改时间较晚的一个
    printf("  -n, --just-print, --dry-run, --recon Only print recipes, do not execute them.\n");  // 只打印命令配方，不实际执行
    printf("  -o file, --old-file=file, --assume-old=file Treat <file> as very old, don't remake it.\n");  // 将 <文件> 当做很旧，不必重新制作
    printf("  -O[type], --output-sync[=type] Synchronize output of parallel jobs by <type>.\n");  // 使用 <类型> 方式同步并行任务输出
    printf("  -p, --print-data-base       Print make's internal database.\n");  // 打印make的内部数据库
    printf("  -q, --question              Run no recipes; exit status says if up to date.\n");  // 不运行任何配方；退出状态说明是否已全部更新
    printf("  -r, --no-builtin-rules      Disable built-in implicit rules.\n");  // 禁用内置隐含规则
    printf("  -R, --no-builtin-variables  Disable built-in variable settings.\n");  // 禁用内置变量设置
    printf("  -s, --silent, --quiet       Don't echo recipes.\n");  // 不输出配方命令
    printf("  --no-silent                 Echo recipes (cancel effect of --silent).\n");  // 对配方进行回显（禁用--silent模式）
    printf("  -S, --no-keep-going, --stop Turn off -k.\n");  // 关闭-k
    printf("  -t, --touch                 Touch targets instead of remaking them.\n");  // touch目标而不是重新制作它们
    printf("  --trace                     Print tracing information.\n");  // 打印跟踪信息
    printf("  -v, --version               Print the version of make and exit.\n");  // 打印make的版本号并退出
    printf("  -w, --print-directory       Print the current directory.\n");  // 打印当前目录
    printf("  --no-print-directory        Turn off -w, even if it was implicitly enabled.\n");  // 关闭-w，即使-w默认开启
    printf("  -W file, --what-if=file, --new-file=file, --assume-new=file Treat <file> as newest.\n");  // 将 <文件> 当做最新
    printf("  --warn-undefined-variables  Warn if an undefined variable is referenced.\n");  // 当引用未定义变量的时候发出警告
}

//预处理与文件读取
int preprocess()
{
    FILE *file = fopen ("Makefile", "r");
    if (!file)
    {
        printf("Error, can't open Makefile\n");
        return 1;
    }

    FILE *output = fopen("Minimake_cleared.mk", "w");        //用于调试的输出文件
    if(!output)
    {
        fclose(file);
        printf("Error,can't creat output file.\n");
        return 1;
    }

    char line[512];             //用于暂时存储行内容
    int line_num = 0;

    while (fgets(line, sizeof(line), file))
    {
        line_num++;
        //去除末尾换行符
        line[strcspn(line, "\n")] = 0;  
        //去除注释
        char *note = strchr(line, '#');
        int len = strlen(line);
        if(note)
        {
            *note = 0;
            len = strlen (line);
            while (len>0&&(line[len-1] == ' '||line[len-1] == '\t'))
            {
                line[--len] = 0;
            }
        }
        //去除行尾空格
        while (len>0&&line[len-1]==' '||line[len-1]=='\t')
        {   
            line[--len]=0;
        }  
        //跳过空行
        if (strlen(line)==0)
        {
            continue;
        }
        //输出结果
        fprintf(output, "%s\n", line);
    }

    fclose(file);
    fclose(output);

    return 0;
}

//检查基本语法规则是否正确
int syntax_check()
{
    char line[512];
    FILE*file = fopen ("Minimake_cleared.mk", "r");
    if(!file)
    {
        printf("Error,can't open file Minimake_cleared.mk\n");
        return 1;
    }

    int in_rule = 0;
    int line_num = 0;

    while(fgets(line, sizeof(line), file))
    {
        line_num++;
        line[strcspn(line, "\n")]=0;

        //跳过空行
        if(strlen(line) == 0)
        {
            continue;
        }

        if(in_rule)
        {
            //认为是命令行
            if(line[0]=='\t')
            {
                //确定是命令行
            }
            else if(strchr(line, ':')!=NULL)
            {
                in_rule = 1;
            }
            else
            {
                //既不是命令行，也不是目标行，报错
                printf("Line %d:Error,expected command or new target\n",line_num);
                fclose(file);
                return 1;
            }
        }
        else
        {   
            //认为是目标行
            if(strchr(line, ':')==NULL)
            {
                printf("Line %d:Error, missing colon in target definition\n",line_num);
                fclose(file);
                return 1;
            }
            else
            {
                in_rule = 1;
            }
        }
    }
    fclose(file);
    return 0;
}

int parse_rules(RULE rules[], int *rule_count)
{
    FILE *file = fopen("Minimake_cleared.mk", "r");
    if(!file)
    {
        printf("Error, can't open processed Makefile\n");
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    int line_num = 0;
    int current_rule = -1;
    int in_commands = 0;

    *rule_count = 0;
    
    printf("=== 开始解析规则 ===\n");  // 调试信息

    while (fgets(line, sizeof(line), file))
    {
        line_num++;
        line[strcspn(line, "\n")] = 0;

        // 跳过空行
        if (strlen(line) == 0) continue;
        
        printf("行 %d: [%s]\n", line_num, line);  // 调试信息

        char *colon = strchr(line, ':');
        
        if (colon && (!in_commands||(in_commands && colon !=NULL)))
        {
            if (*rule_count >= MAX_RULES) 
            {
                printf("Error: Too many rules (max %d)\n", MAX_RULES);
                fclose(file);
                return 1;
            }

            //结束上一个规则
            if(in_commands)
            {
                printf("结束规则 #%d,开始新规则\n",current_rule);
            }

            current_rule = (*rule_count);
            (*rule_count)++;  // 先赋值再增加！
            
            printf("发现新规则 #%d\n", current_rule);  // 调试信息

            // 初始化规则
            rules[current_rule].dep_count = 0;
            rules[current_rule].cmd_count = 0;
            rules[current_rule].line_num = line_num;

            // 解析目标（在冒号前）
            *colon = 0;
            char *target = line;
            // 去除目标名前后的空格
            while (*target == ' ' || *target == '\t') target++;
            int target_len = strlen(target);
            while (target_len > 0 && (target[target_len-1] == ' ' || target[target_len-1] == '\t')) {
                target[--target_len] = 0;
            }
            
            if (strlen(target) == 0) {
                printf("错误：第%d行目标名为空\n", line_num);
                fclose(file);
                return 1;
            }
            
            strncpy(rules[current_rule].target, target, MAX_FILENAME-1);
            printf("目标: %s\n", rules[current_rule].target);  // 调试信息

            // 解析依赖（在冒号后）
            char *deps = colon + 1;
            char *dep = strtok(deps, " \t");
            while(dep && rules[current_rule].dep_count < MAX_DEPENDENCIES)
            {
                // 去除依赖前后的空格
                while (*dep == ' ' || *dep == '\t') dep++;
                int dep_len = strlen(dep);
                while (dep_len > 0 && (dep[dep_len-1] == ' ' || dep[dep_len-1] == '\t')) {
                    dep[--dep_len] = 0;
                }
                
                if (strlen(dep) > 0) {
                    strncpy(rules[current_rule].dependence[rules[current_rule].dep_count], 
                           dep, MAX_FILENAME-1);
                    printf("依赖 %d: %s\n", rules[current_rule].dep_count, dep);  // 调试信息
                    rules[current_rule].dep_count++;
                }
                dep = strtok(NULL, " \t");
            }
            in_commands = 1;
        }
        else if (in_commands && line[0] == '\t' && current_rule >= 0)
        {
            if (rules[current_rule].cmd_count < MAX_COMMANDS) 
            {
                // 跳过tab，复制命令内容
                char *cmd = line + 1;  // 跳过第一个tab
                // 去除命令前的空格
                while (*cmd == ' ' || *cmd == '\t') cmd++;
                
                if (strlen(cmd) > 0) {
                    strncpy(rules[current_rule].command[rules[current_rule].cmd_count], 
                           cmd, MAX_LINE_LENGTH-1);
                    printf("命令 %d: %s\n", rules[current_rule].cmd_count, cmd);  // 调试信息
                    rules[current_rule].cmd_count++;
                }
            }
        }
        else if (strlen(line) > 0 && line[0] != '\t' && strchr(line, ':') == NULL)
        {
            // 遇到既不是命令也不是目标的行，结束当前规则
            printf("结束规则 #%d\n", current_rule);  // 调试信息
            in_commands = 0;
            current_rule = -1;
        }
    }
    
    printf("=== 解析完成，共找到 %d 个规则 ===\n", *rule_count);  // 调试信息
    fclose(file);
    return 0;
}

//检查目标是否存在重复
int check_duplicates(RULE rules[], int rule_count)
{
    for (int i = 0; i < rule_count; i++) 
    {
        for (int j = i + 1; j < rule_count; j++) 
        {
            if (strcmp(rules[i].target, rules[j].target) == 0) 
            {
                printf("Line %d: Duplicate target definition '%s'\n", rules[j].line_num, rules[j].target);
                return 1;
            }
        }
    }
    return 0;
}

//检查文件是否存在
int file_exists(const char* filename) 
{
    FILE* file = fopen(filename, "r");
    if (file) 
    {
        fclose(file);
        return 1;
    }
    return 0;
}

//检查是不是目标项
int is_target(RULE rules[], int rule_count, const char* name) 
{
    for (int i = 0; i < rule_count; i++) 
    {
        if (strcmp(rules[i].target, name) == 0) 
        {
            return 1;
        }
    }
    return 0;
}

//检查依赖项是否存在
int validate_dependencies(RULE rules[], int rule_count)
{
    for (int i = 0; i < rule_count; i++) 
    {
        for (int j = 0; j < rules[i].dep_count; j++) 
        {
            const char* dep = rules[i].dependence[j];
            
            if (!file_exists(dep) && !is_target(rules, rule_count, dep)) 
            {
                printf("Line %d: Invalid dependency '%s'\n", 
                       rules[i].line_num, dep);
                return 1;
            }
        }
    }
    return 0;
}

//主函数
int main(int argc, char *argv[])
{
    int verbose = 0;        //详细模式参数
    int rule_count=0;
    RULE rules[MAX_RULES];
    char *target_name = NULL;

    //参数解析
    for (int i = 1;i < argc; i++)
    {
        //检查是否有帮助选项
        if (strcmp(argv[i],"--help")==0||strcmp(argv[i],"-h")==0)
        {
            print_help();
            return 0;
        }
        //检查打开详细模式
        else if (strcmp(argv[i], "--verbose") == 0 || strcmp(argv[i], "-v") == 0)
        {
            verbose = 1;
            printf("Verbose mode enabled\n");
        }
        else if(argv[i][0]=='-')
        {
            printf("Unknown option: %s\n", argv[i]); 
            printf("Use --help for usage information\n");
            return 1;
        }
        else 
        {
            target_name = argv[i];
        }
    }

     // 执行各阶段
    if (preprocess() != 0) return 1;
    if (syntax_check() != 0) return 1;
    if (parse_rules(rules, &rule_count) != 0) return 1;
    if (check_duplicates(rules, rule_count) != 0) return 1;
    if (validate_dependencies(rules, rule_count) != 0) return 1;

    printf("All checks passed! Found %d rules\n", rule_count);

    //详细模式打印解析结果
    // 在main函数的verbose输出部分
    if (verbose) 
    {
        printf("\n=== 详细解析结果 ===\n");
        printf("共找到 %d 个规则:\n", rule_count);
    
        if (rule_count == 0) {
            printf("警告：没有找到任何规则！\n");
        }
    
        for (int i = 0; i < rule_count; i++) 
        {
            printf("\n规则 #%d (在第 %d 行):\n", i, rules[i].line_num);
            printf("  目标: '%s'\n", rules[i].target);
            printf("  依赖 (%d 个): ", rules[i].dep_count);
        
            if (rules[i].dep_count == 0) 
            {
                printf("无");
            }    
            else 
            {
                for (int j = 0; j < rules[i].dep_count; j++) 
                {
                    printf("'%s' ", rules[i].dependence[j]);
                }
            }
            printf("\n");
        
            printf("  命令 (%d 个):\n", rules[i].cmd_count);
            if (rules[i].cmd_count == 0) 
            {
                printf("    无命令\n");
            } 
            else 
            {
                for (int j = 0; j < rules[i].cmd_count; j++) 
                {
                    printf("    %d: %s\n", j, rules[i].command[j]);
                }
            }
        }
        printf("\n=== 详细解析结束 ===\n");
    }
    
    // 阶段三：依赖图构建和拓扑排序
    GraphNode graph[MAX_GRAPH_NODES];
    int graph_size = 0;                 //图中实际节点的数量
    int order[MAX_GRAPH_NODES];         //存储拓扑排序结果
    
    if (build_dependency_graph(rules, rule_count, graph, &graph_size) != 0) 
    {
        return 1;
    }
    
    int order_size = topological_sort(graph, graph_size, order);
    if (order_size == -1) 
    {
        return 1;
    }

    mark_nodes_to_build(graph, graph_size, target_name);

    // 执行构建
    if (!target_name && rule_count > 0) 
    {
        target_name = rules[0].target;
        printf("使用默认目标: %s\n", target_name);
    }
    
    if (target_name) 
    {
        printf("\n=== 开始构建过程 ===\n");
        
        // 按照拓扑顺序构建所有目标
        for (int i = 0; i < order_size; i++) 
        {
            GraphNode* node = &graph[order[i]];
            if (node->is_target&&node->should_build) 
            {
                if (execute_build(rules, rule_count, node->filename) != 0) 
                {
                    return 1;
                }
            }
        }
        
        printf("\n=== 构建完成 ===\n");
    } 
    else 
    {
        printf("Error: 未指定构建目标\n");
        return 1;
    }

    // 释放图内存
    for (int i = 0; i < graph_size; i++) 
    {
        free(graph[i].edges);
    }

    return 0;
}

