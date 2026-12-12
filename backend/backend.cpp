#include "backend.hpp"

//____________________________________________________________________________
node_t* load_node(FILE* file, node_t* parent, char** variables)
{
    assert(file);
    assert(variables);

    char buffer[BUFFER_SIZE] = {};
    fscanf(file, "%63s", buffer);

    if (strcmp(buffer, "nil") == 0) return NULL;    //пустой потомок

    node_t* node = (node_t*) calloc(1, sizeof(node_t));
    node -> parent = parent;

    fscanf(file, "%63s", buffer);
    if (strcmp(buffer, "NUM") == 0)
    {
        node -> type = TYPE_NUM;

        fscanf(file, "%d", &node -> num);
    }
    else if (strcmp(buffer, "VAR") == 0)
    {
        node -> type = TYPE_VAR;

        char name[BUFFER_SIZE] = {};
        fscanf(file, "%63s", name);

        node -> var = get_name_id(name, variables);
    }
    else if (strcmp(buffer, "OP") == 0)
    {
        node -> type = TYPE_OP;

        char op_name[BUFFER_SIZE] = {};
        fscanf(file, "%63s", op_name);

        node -> op = str_to_op(op_name);

        if (node -> op == OP_NOT_OP)
        {
            printf(MY_RED "Unknown operation '%s'\n" CRESET, op_name);
            free(node);
            return NULL;
        }
    }
    else
    {
        printf(MY_RED "Error in load_node: unknown token '%s'\n" CRESET, buffer);
        free(node);
        return NULL;
    }

    node -> left  = load_node(file, node, variables);
    node -> right = load_node(file, node, variables);

    fscanf(file, "%63s", buffer);   // ")"
    return node;
}

//____________________________________________________________________________
operations str_to_op(char* op_name)
{
    assert(op_name);

    for (size_t i = 0; i < sizeof(OP_TABLE) / sizeof(OP_TABLE[0]); i++)
    {
        if (strcmp(op_name, OP_TABLE[i].str) == 0)
        {
            return OP_TABLE[i].op;
        }
    }

    return OP_NOT_OP;
}

//____________________________________________________________________________
int get_name_id(char* name, char** variables)
{
    assert(name);
    assert(variables);

    int i = 0;
    for (i = 0; i < VAR_CAPACITY; i++)
    {
        if (variables[i] == NULL)
        {
            variables[i] = strdup(name);
            return i;
        }

        if (strcmp(name, variables[i]) == 0)
        {
            return i;
        }
    }

    printf(MY_RED "Too many variables\n" CRESET);
    return -1;
}

//____________________________________________________________________________
void gen_expr(FILE* file, node_t* node)
{
    assert(file);
    assert(node);

    switch (node -> type)
    {
        case TYPE_NUM:
            fprintf(file, "PUSH %d\n", node -> num);
            break;
        case TYPE_VAR:
            fprintf(file, "PUSH [%d]\n", node -> var);
            break;
        case TYPE_OP:
            if (node -> left)
                gen_expr(file, node -> left);
            if (node -> right)
                gen_expr(file, node -> right);
            fprintf(file, "%s\n", op_to_asm(node -> op));
            break;
        default:
            printf(MY_RED "Error in gen_expr\n" CRESET);
            break;
    }
}

//____________________________________________________________________________
const char* op_to_asm(operations op)
{
    switch (op)
    {
        case OP_ADD: return "ADD";
        case OP_SUB: return "SUB";
        case OP_MUL: return "MUL";
        case OP_DIV: return "DIV";
        default: return "???";
    }
}

//____________________________________________________________________________
void gen_stmt(FILE* file, node_t* node, int* label_cnt)
{
    assert(file);
    assert(node);

    switch (node -> op)
    {
        case OP_ASSIGN:
            gen_expr(file, node -> right);
            fprintf(file, "POP [%d]\n", node -> left -> var);
            break;
        case OP_SEQ:
            gen_stmt(file, node -> left, label_cnt);
            gen_stmt(file, node -> right, label_cnt);
            break;
        case OP_IF:
            gen_if(file, node, label_cnt);
            break;
        case OP_WHILE:
            gen_while(file, node, label_cnt);
            break;
        case OP_IN:
            fprintf(file, "IN\nPOP [%d]\n", node -> left -> var);
            break;
        case OP_OUT:
            gen_expr(file, node -> left);
            fprintf(file, "OUT\n");
            break;
        case OP_ELSE:
        case OP_NOT_OP:
        default:
            printf(MY_RED "Error in gen_stmt\n" CRESET);
    }
}

//____________________________________________________________________________
void gen_if(FILE* file, node_t* node, int* label_cnt)
{
    assert(file);
    assert(node);

    int id = (*label_cnt)++;
    node_t* else_branch = node -> right;

    gen_expr(file, node -> left);
    fprintf(file, "PUSH 0\nJBE ELSE_%d\n", id);

    gen_stmt(file, else_branch -> left, label_cnt);
    fprintf(file, "JMP END_%d\n", id);

    fprintf(file, ":ELSE_%d:\n", id);
    if (else_branch -> right)
        gen_stmt(file, else_branch -> right, label_cnt);

    fprintf(file, ":END_%d\n", id);
}

//____________________________________________________________________________
void gen_while(FILE* file, node_t* node, int* label_cnt)
{
    int id = (*label_cnt)++;

    fprintf(file, ":WHILE_%d:\n", id);
    gen_expr(file, node -> left);
    fprintf(file, "PUSH 0\nJBE END_%d\n", id);

    gen_stmt(file, node -> right, label_cnt);
    fprintf(file, "JMP WHILE_%d\n", id);

    fprintf(file, ":END_%d:\n", id);
}

//____________________________________________________________________________