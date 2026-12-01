#include "camera.h"
#include "image_writer.h"
#include "scenes.h"

void print_help() {
    std::cout << "Употреба: ./raytracer [опции]\n"
                 "  --scene ИМЕ   normals, diffuse, materials, camera, defocus, final (по подразбиране final)\n"
                 "  --width N     ширина в пиксели (800)\n"
                 "  --spp N       лъчи на пиксел (100)\n"
                 "  --depth N     най-много отскачания (50)\n"
                 "  --threads N   брой нишки (всички ядра)\n"
                 "  --no-bvh      без BVH (проверява всички сфери)\n"
                 "  --no-gamma    без гама корекция\n"
                 "  --out ФАЙЛ    изходен файл .png или .ppm (image.png)\n";
}

int main(int argc, char* argv[]) {
    std::string scene = "final";
    std::string out = "image.png";
    bool use_bvh = true;
    bool gamma = true;
    threads = std::thread::hardware_concurrency();

    for (int i = 1; i < argc; i++) {
        std::string arg = argv[i];
        bool has_value = (i + 1 < argc);

        if (arg == "--scene" && has_value) scene = argv[++i];
        else if (arg == "--width" && has_value) image_width = atoi(argv[++i]);
        else if (arg == "--spp" && has_value) samples_per_pixel = atoi(argv[++i]);
        else if (arg == "--depth" && has_value) max_depth = atoi(argv[++i]);
        else if (arg == "--threads" && has_value) threads = atoi(argv[++i]);
        else if (arg == "--out" && has_value) out = argv[++i];
        else if (arg == "--no-bvh") use_bvh = false;
        else if (arg == "--no-gamma") gamma = false;
        else {
            print_help();
            return 1;
        }
    }
    if (threads < 1)
        threads = 1;

    if (!build_scene(scene)) {
        std::cout << "Няма такава сцена: " << scene << std::endl;
        print_help();
        return 1;
    }

    std::cout << "Сцена: " << scene << ", сфери: " << world.size()
              << ", " << image_width << " px, " << samples_per_pixel << " лъча/пиксел"
              << ", нишки: " << threads << std::endl;

    if (use_bvh)
        tree = build_bvh(world, 0, world.size());

    render();

    if (!write_image(out, image_width, image_height, pixels, gamma)) {
        std::cout << "Грешка при запис на " << out << std::endl;
        return 1;
    }
    std::cout << "Записано: " << out << " (" << image_width << "x" << image_height << ")" << std::endl;
    return 0;
}
