#ifndef SCENES_H
#define SCENES_H

#include "camera.h"

void scene_normals() {
    material* gray = new_matte(vec3(0.5, 0.5, 0.5));
    world.push_back(new sphere(vec3(0, 0, -1), 0.5, gray));
    world.push_back(new sphere(vec3(0, -100.5, -1), 100, gray));
    show_normals = true;
}

void scene_diffuse() {
    material* gray = new_matte(vec3(0.5, 0.5, 0.5));
    world.push_back(new sphere(vec3(0, 0, -1), 0.5, gray));
    world.push_back(new sphere(vec3(0, -100.5, -1), 100, gray));
}

void scene_materials() {
    material* ground = new_matte(vec3(0.8, 0.8, 0.0));
    material* center = new_matte(vec3(0.1, 0.2, 0.5));
    material* glass = new_glass(1.5);
    material* bubble = new_glass(1.0 / 1.5);
    material* gold = new_metal(vec3(0.8, 0.6, 0.2), 0.3);

    world.push_back(new sphere(vec3(0, -100.5, -1), 100, ground));
    world.push_back(new sphere(vec3(0, 0, -1.2), 0.5, center));
    world.push_back(new sphere(vec3(-1, 0, -1), 0.5, glass));
    world.push_back(new sphere(vec3(-1, 0, -1), 0.4, bubble));
    world.push_back(new sphere(vec3(1, 0, -1), 0.5, gold));
}

void scene_camera() {
    scene_materials();
    vfov = 20;
    lookfrom = vec3(-2, 2, 1);
    lookat = vec3(0, 0, -1);
}

void scene_defocus() {
    scene_camera();
    defocus_angle = 10;
    focus_dist = 3.4;
}

std::mt19937 scene_generator(42);

double scene_random() {
    std::uniform_real_distribution<double> distribution(0.0, 1.0);
    return distribution(scene_generator);
}

void scene_final() {
    material* checker = new_checker(0.32, vec3(0.2, 0.3, 0.1), vec3(0.9, 0.9, 0.9));
    world.push_back(new sphere(vec3(0, -1000, 0), 1000, checker));

    for (int a = -11; a < 11; a++) {
        for (int b = -11; b < 11; b++) {
            double choose = scene_random();
            double x = a + 0.9 * scene_random();
            double z = b + 0.9 * scene_random();
            vec3 center(x, 0.2, z);

            if (length(center - vec3(4, 0.2, 0)) <= 0.9)
                continue;

            material* mat;
            if (choose < 0.8) {
                vec3 c1(scene_random(), scene_random(), scene_random());
                vec3 c2(scene_random(), scene_random(), scene_random());
                mat = new_matte(c1 * c2);
            } else if (choose < 0.95) {
                double r = 0.5 + 0.5 * scene_random();
                double g = 0.5 + 0.5 * scene_random();
                double bl = 0.5 + 0.5 * scene_random();
                double fuzz = 0.5 * scene_random();
                mat = new_metal(vec3(r, g, bl), fuzz);
            } else {
                mat = new_glass(1.5);
            }
            world.push_back(new sphere(center, 0.2, mat));
        }
    }

    world.push_back(new sphere(vec3(0, 1, 0), 1.0, new_glass(1.5)));
    world.push_back(new sphere(vec3(-4, 1, 0), 1.0, new_matte(vec3(0.4, 0.2, 0.1))));
    world.push_back(new sphere(vec3(4, 1, 0), 1.0, new_metal(vec3(0.7, 0.6, 0.5), 0.0)));

    vfov = 20;
    lookfrom = vec3(13, 2, 3);
    lookat = vec3(0, 0, 0);
    defocus_angle = 0.6;
    focus_dist = 10.0;
}

bool build_scene(std::string name) {
    if (name == "normals") scene_normals();
    else if (name == "diffuse") scene_diffuse();
    else if (name == "materials") scene_materials();
    else if (name == "camera") scene_camera();
    else if (name == "defocus") scene_defocus();
    else if (name == "final") scene_final();
    else return false;
    return true;
}

#endif
