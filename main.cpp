#include <exception>
#include <iostream>

#include "SceneParser.h"
#include "Renderer.h"

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Usage: rasterizer <input_file.json>\n";
        return 1;
    }

    try {
        Scene scene = ParseScene(argv[1]);

        Renderer renderer;
        renderer.RenderScene(scene);
    } catch (const std::exception& e) {
        std::cerr << "ERROR: " << e.what() << "\n";
        return 1;
    }

    return 0;
}
