#include "backend.hpp"

int main()
{
    const char*  DATA_TREE = "../data/data_tree.txt";
    const char*  ASM_FILE  = "../data/data_asm.asm";

    char** variables = (char**) calloc(VAR_CAPACITY, BUFFER_SIZE);
    node_t* root = (node_t*) calloc(1, sizeof(node_t));

    FILE* file_tree = fopen(DATA_TREE, "r");
    root = load_node(file_tree, NULL, variables);
    fclose(file_tree);

    int label_cnt = 0;

    FILE* file_asm = fopen(ASM_FILE, "w");
    gen_stmt(file_asm, root, &label_cnt);
    fprintf(file_asm, "HLT\n");
    fclose(file_asm);
}