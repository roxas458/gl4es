#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "../src/gl/shader_comments.h"

static void check(const char *input, const char *expected)
{
    char buf[1024];
    assert(strlen(input) < sizeof(buf));
    strcpy(buf, input);
    gl4es_strip_shader_comments(buf);
    assert(strcmp(buf, expected) == 0);
}

int main(void)
{
    check("", "");
    check("float x = a/b;", "float x = a/b;");
    check("float/**/x;", "float x;");
    check("a/* one\n two\r\nthree */b", "a \n\r\nb");
    check("x// comment\n y", "x \n y");
    check("x// tail", "x ");
    check("x// first\\\r\ncontinued\n y", "x \r\n\n y");
    check("/* comment */#version 120\n", " #version 120\n");
    check("#include \"a//b\"\n", "#include \"a//b\"\n");
    check("/**//**/x", "  x");
    check("x/", "x/");
    puts("11 shader comment checks passed");
    return 0;
}
