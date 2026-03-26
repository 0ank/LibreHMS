#include<stdlib.h>
#include<string.h>

int main(int argc, char** argv)
{
    if(argc > 1)
    {
        for(size_t i = 1; i < argc; i++)
        {
            if(strcmp(argv[i], "self") == 0)
            {
                return system("mv ./cproj ./cproj.old && cc ./cproj.c -o ./cproj -O3");
            }
            else if(strcmp(argv[i], "build") == 0)
            {
build:
                return system("cc has-acc-id.c -o has-acc-id -O3");
            }
        }
    }
    else goto build;
    return 0;
}
