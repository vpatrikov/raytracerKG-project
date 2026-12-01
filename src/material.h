#ifndef MATERIAL_H
#define MATERIAL_H

#include "vec3.h"

const int MATTE = 0;
const int METAL = 1;
const int GLASS = 2;

struct material {
    int type;
    vec3 albedo;
    double fuzz;
    double refraction_index;
    bool checker;
    vec3 albedo2;
    double checker_size;
};

struct hit_record {
    vec3 p;
    vec3 normal;
    material* mat;
    double t;
    bool front_face;
};

material* new_matte(vec3 color) {
    material* m = new material();
    m->type = MATTE;
    m->albedo = color;
    m->checker = false;
    return m;
}

material* new_checker(double size, vec3 color1, vec3 color2) {
    material* m = new_matte(color1);
    m->checker = true;
    m->albedo2 = color2;
    m->checker_size = size;
    return m;
}

material* new_metal(vec3 color, double fuzz) {
    material* m = new material();
    m->type = METAL;
    m->albedo = color;
    if (fuzz > 1)
        fuzz = 1;
    m->fuzz = fuzz;
    return m;
}

material* new_glass(double index) {
    material* m = new material();
    m->type = GLASS;
    m->refraction_index = index;
    return m;
}

vec3 matte_color(material* m, vec3 p) {
    if (!m->checker)
        return m->albedo;
    int x = (int)floor(p.x / m->checker_size);
    int y = (int)floor(p.y / m->checker_size);
    int z = (int)floor(p.z / m->checker_size);
    if ((x + y + z) % 2 == 0)
        return m->albedo;
    return m->albedo2;
}

bool scatter_matte(ray r_in, hit_record& rec, vec3& attenuation, ray& scattered) {
    vec3 direction = rec.normal + random_unit_vector();

    if (length_squared(direction) < 1e-16)
        direction = rec.normal;

    scattered = ray(rec.p, direction);
    attenuation = matte_color(rec.mat, rec.p);
    return true;
}

bool scatter_metal(ray r_in, hit_record& rec, vec3& attenuation, ray& scattered) {
    vec3 reflected = reflect(r_in.direction, rec.normal);
    reflected = unit_vector(reflected) + rec.mat->fuzz * random_unit_vector();
    scattered = ray(rec.p, reflected);
    attenuation = rec.mat->albedo;
    return dot(scattered.direction, rec.normal) > 0;
}

bool scatter_glass(ray r_in, hit_record& rec, vec3& attenuation, ray& scattered) {
    attenuation = vec3(1, 1, 1);

    double ratio;
    if (rec.front_face)
        ratio = 1.0 / rec.mat->refraction_index;
    else
        ratio = rec.mat->refraction_index;

    vec3 unit_direction = unit_vector(r_in.direction);
    double cos_theta = fmin(dot(-unit_direction, rec.normal), 1.0);
    double sin_theta = sqrt(1.0 - cos_theta * cos_theta);

    bool cannot_refract = ratio * sin_theta > 1.0;

    double r0 = (1 - ratio) / (1 + ratio);
    r0 = r0 * r0;
    double reflectance = r0 + (1 - r0) * pow(1 - cos_theta, 5);

    vec3 direction;
    if (cannot_refract || reflectance > random_double())
        direction = reflect(unit_direction, rec.normal);
    else
        direction = refract(unit_direction, rec.normal, ratio);

    scattered = ray(rec.p, direction);
    return true;
}

bool scatter(ray r_in, hit_record& rec, vec3& attenuation, ray& scattered) {
    if (rec.mat->type == MATTE)
        return scatter_matte(r_in, rec, attenuation, scattered);
    if (rec.mat->type == METAL)
        return scatter_metal(r_in, rec, attenuation, scattered);
    return scatter_glass(r_in, rec, attenuation, scattered);
}

#endif
