#ifndef CAMERA_H
#define CAMERA_H

#include "bvh.h"

double aspect_ratio = 16.0 / 9.0;
int image_width = 800;
int samples_per_pixel = 100;
int max_depth = 50;
int threads = 1;

double vfov = 90;
vec3 lookfrom(0, 0, 0);
vec3 lookat(0, 0, -1);
vec3 vup(0, 1, 0);
double defocus_angle = 0;
double focus_dist = 10;
bool show_normals = false;

int image_height;
std::vector<vec3> pixels;

vec3 pixel00;
vec3 pixel_delta_u;
vec3 pixel_delta_v;
vec3 defocus_disk_u;
vec3 defocus_disk_v;

void setup_camera() {
    image_height = (int)(image_width / aspect_ratio);
    if (image_height < 1)
        image_height = 1;

    double h = tan(degrees_to_radians(vfov) / 2);
    double viewport_height = 2 * h * focus_dist;
    double viewport_width = viewport_height * image_width / image_height;

    vec3 w = unit_vector(lookfrom - lookat);
    vec3 u = unit_vector(cross(vup, w));
    vec3 v = cross(w, u);

    vec3 viewport_u = viewport_width * u;
    vec3 viewport_v = viewport_height * -v;

    pixel_delta_u = viewport_u / image_width;
    pixel_delta_v = viewport_v / image_height;

    vec3 upper_left = lookfrom - focus_dist * w - viewport_u / 2 - viewport_v / 2;
    pixel00 = upper_left + 0.5 * (pixel_delta_u + pixel_delta_v);

    double defocus_radius = focus_dist * tan(degrees_to_radians(defocus_angle / 2));
    defocus_disk_u = defocus_radius * u;
    defocus_disk_v = defocus_radius * v;
}

ray get_ray(int i, int j) {
    double dx = random_double() - 0.5;
    double dy = random_double() - 0.5;
    vec3 pixel_point = pixel00 + (i + dx) * pixel_delta_u + (j + dy) * pixel_delta_v;

    vec3 origin = lookfrom;
    if (defocus_angle > 0) {
        vec3 p = random_in_unit_disk();
        origin = lookfrom + p.x * defocus_disk_u + p.y * defocus_disk_v;
    }
    return ray(origin, pixel_point - origin);
}

vec3 ray_color(ray r, int depth) {
    if (depth <= 0)
        return vec3(0, 0, 0);

    hit_record rec;

    if (hit_world(r, 0.001, INF, rec)) {
        if (show_normals)
            return 0.5 * (rec.normal + vec3(1, 1, 1));

        ray scattered;
        vec3 attenuation;
        if (scatter(r, rec, attenuation, scattered))
            return attenuation * ray_color(scattered, depth - 1);
        return vec3(0, 0, 0);
    }

    vec3 d = unit_vector(r.direction);
    double a = 0.5 * (d.y + 1.0);
    return (1.0 - a) * vec3(1, 1, 1) + a * vec3(0.5, 0.7, 1.0);
}

void render_rows(int k) {
    for (int j = k; j < image_height; j += threads) {
        for (int i = 0; i < image_width; i++) {
            vec3 sum(0, 0, 0);
            for (int s = 0; s < samples_per_pixel; s++) {
                ray r = get_ray(i, j);
                sum = sum + ray_color(r, max_depth);
            }
            pixels[j * image_width + i] = sum / samples_per_pixel;
        }
    }
}

void render() {
    setup_camera();
    pixels.resize(image_width * image_height);
    double start = now_seconds();

    std::vector<std::thread> workers;
    for (int k = 0; k < threads; k++)
        workers.push_back(std::thread(render_rows, k));

    for (int k = 0; k < threads; k++)
        workers[k].join();

    std::cout << "Готово за " << now_seconds() - start << " s." << std::endl;
}

#endif
