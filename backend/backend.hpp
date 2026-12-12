#ifndef BACKEND_HPP
#define BACKEND_HPP

//____________________________________________________________________________
typedef int tree_elem_t;

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <sys/stat.h>
#include <string.h>
#include <stdbool.h>
#include <assert.h>

#include "../colours.hpp"

//____________________________________________________________________________
const size_t BUFFER_SIZE  = 64; //нужно менять в backend.cpp размер читаемой строки
const size_t VAR_CAPACITY = 64;
extern const char*  DATA_TREE;
extern const char*  ASM_FILE;

//____________________________________________________________________________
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

//____________________________________________________________________________
node_t* load_node(FILE* file, node_t* parent, char** variables);
operations str_to_op(char* op_name);
int get_name_id(char* name, char** variables);
void gen_expr(FILE* file, node_t* node);
const char* op_to_asm(operations op);
void gen_stmt(FILE* file, node_t* node, int* label_cnt);
void gen_if(FILE* file, node_t* node, int* label_cnt);
void gen_while(FILE* file, node_t* node, int* label_cnt);

//____________________________________________________________________________
#endif