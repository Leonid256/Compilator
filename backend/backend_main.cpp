#include "backend.hpp"

int main()
{
    char** variables = (char**) calloc(VAR_CAPACITY, BUFFER_SIZE);

    FILE* file = fopen(DATA_TREE, "r");
    load_node(file, NULL, variables);

}