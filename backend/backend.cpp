#include "backend.hpp"

//____________________________________________________________________________
node_t* load_node(FILE* file, node_t* parent, const char** variables)
{
    assert(file);
    assert(parent);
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
operations str_to_op(const char* op_name)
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
int get_name_id(const char* name, const char** variables)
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