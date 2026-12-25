#include <fcntl.h>
#include <unistd.h>
#include <string_view>
#include <cstdio>
#include <iostream>

int writeCapslock(std::string_view st)
{
    int fd = open("/sys/class/leds/input4::capslock/brightness", O_WRONLY);
    if (fd == -1)
    {
        perror("open brightness error");
        return -1;
    }
    ssize_t written = write(fd, st.data(), 1);
    if (written == -1)
    {
        perror("Coudn't type to the file");
        close(fd);
        return -1;
    }
    close(fd);
    return 0;
}

int main(int argc, char *argv[])
{

    if (argc != 2)
    {
        std::cerr << "Usage ./capslock [0/1]\n";
        return 1;
    }
    std::string_view value{argv[1]};

    if (value == "0" || value == "1")
    {
        if (writeCapslock(value) == -1)
        {
            return 1;
        }
    }
    else
    {
        std::cerr << "Usage: capslock <0|1>\n";
        return 1;
    }

    return 0;
}