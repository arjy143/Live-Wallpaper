#include <cstdio>
#include <filesystem>
#include <unistd.h>

int main()
{
    try
    {
        char buffer[4096] = {};

        if (::readlink("proc/self/exe", buffer, sizeof(buffer) -1) > 0)
        {
            std::filesystem::current_path(
                    std::filesystem::path(buffer).parent_path());
        }

        //initialise ring buffer
        //initialise audio capture using pipewire
        //initialise dsp analyser
        //initialise renderer
        //while renderer.running is true, render
        //
    
    }
    catch (const std::exception& e) {
        std::fprintf(stderr, "Fatal error: %s\n", e.what());
    }
}


