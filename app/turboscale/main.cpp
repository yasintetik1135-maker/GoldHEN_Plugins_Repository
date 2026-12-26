#include <cstdio>
#include <orbis/libkernel.h>

int main()
{
    setvbuf(stdout, nullptr, _IONBF, 0);

    printf("[TurboScale] Application started\n");
    printf("[TurboScale] Version 0.20\n");
    printf("[TurboScale] PS4 Slim / GoldHEN 12.52\n");

    while (true)
        sceKernelUsleep(1000000);

    return 0;
}
