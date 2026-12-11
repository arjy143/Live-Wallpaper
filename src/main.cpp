//#include "renderer/renderer.hpp"
#include "audio/ring_buffer.hpp"
//#include "audio/capture.hpp"
//#include "dsp/analyser.hpp"

#include <cstdio>
#include <filesystem>
#include <unistd.h>

int main()
{
    try
    {
        char buffer[4096] = {};

        // if (::readlink("proc/self/exe", buffer, sizeof(buffer) -1) > 0)
        // {
        //     std::filesystem::current_path(
        //             std::filesystem::path(buffer).parent_path());
        // }

        // RingBuffer<float, 65536> buffer;
        // Capture{buffer};
        // Analyser analyser{buffer};
        // Renderer renderer{analyser, "Live Wallpaper", 800, 600};
        
        // while (renderer.running())
        // {
        //     renderer.render();
        // }

        return 0;
    
    }
    catch (const std::exception& e) {
        std::fprintf(stderr, "Fatal error: %s\n", e.what());
    }
}


