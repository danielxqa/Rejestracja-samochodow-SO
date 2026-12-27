#include <stdio.h>
#include <unistd.h>

int main(void)
{
    printf("Petent: PID = %ld\n", (long)getpid());

    return 0;
}
