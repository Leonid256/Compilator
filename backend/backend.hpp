#ifndef BACKEND_HPP
#define BACKEND_HPP

//____________________________________________________________________________
typedef int32_t tree_elem_t;

#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <string.h>
#include <stdbool.h>
#include <assert.h>

#include "../colours.hpp"

//____________________________________________________________________________
const size_t BUFFER_SIZE  = 64; //нужно менять в backend.cpp размер читаемой строки
const size_t VAR_CAPACITY = 64;
const char*  DATA_TREE = "data_tree.txt";

//____________________________________________________________________________
enum type_node
{
    TYPE_NUM,
    TYPE_VAR,
    TYPE_OP,
};

struct node_t
{
    type_node type;
    union
    {
        operations op;
        int var;
        tree_elem_t num;
    };
    node_t* left;
    node_t* right;
    node_t* parent;
};

enum operations
{
    #define X(id, str) id,
    #include "op.txt"
    #undef X
};

struct op_table_t
{
    operations op;
    const char* str;
};

const op_table_t OP_TABLE[] =
{
    #define X(id, str) {id, str},
    #include "op.txt"
    #undef X
};

//____________________________________________________________________________
node_t* load_node(FILE* file, node_t* parent, const char** variables);
operations str_to_op(const char* op_name);
int get_name_id(const char* name, const char** variables);

//____________________________________________________________________________
#endif