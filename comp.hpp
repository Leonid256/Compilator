#include <stdio.h>
#include <assert.h>
#include <stdlib.h>
#include <sys/stat.h>

size_t len_of_file(const char* name);
void syntax_error();
int get_g(char* str);
int get_n();
int get_e();
int get_t();
int get_p();