#include <stdio.h>

int main(void)
{
    FILE *fp = fopen("test.txt", "w");

    fprintf(fp, "Hello\n");

    fclose(fp);
}