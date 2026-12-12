#include "comp.hpp"

char* s = NULL;
int p = 0;

int main()
{
    size_t size_file = len_of_file("data.txt");

    s = (char*)calloc(size_file, sizeof(char));
    FILE* file = fopen("data.txt", "r");

    fread(s, sizeof(char), size_file, file);

    int value = get_g(s);
    printf("%d\n", value);
}

size_t len_of_file(const char* name)
{
    struct stat file_info;
    stat(name, &file_info);

    return file_info.st_size;
}

void syntax_error()
{
    printf("Tyi typoe dolboebskoe ghivotnoe, error in code fuck your vrother\n");
}

int get_g(char* str)
{
    s = str;
    p = 0;
    int val = get_e();
    if (s[p] != '$')
        syntax_error();
    p++;

    return val;
}

int get_e()
{
    int val = get_t();
    while (s[p] == '+' || s[p] == '-')
    {
        int op = s[p];
        p++;
        int val_2 = get_t();
        if (op == '+')
            val += val_2;
        else
            val -= val_2;
    }

    return val;
}

int get_t()
{
    int val = get_p();
    while (s[p] == '*' || s[p] == '/')
    {
        int op = s[p];
        p++;
        int val_2 = get_p();
        if (op == '*')
            val *= val_2;
        else
            val /= val_2;
    }

    return val;
}

int get_p()
{
    if (s[p] == '(')
    {
        p++;
        int val = get_e();
        assert(s[p] == ')');
        p++;

        return val;
    }
    else
        return get_n();
}

int get_n()
{
    int val = 0;
    while ('0' <= s[p] && s[p] <= '9')
    {
        val = val * 10 + s[p] - '0';
        p++;
    }

    return val;
}