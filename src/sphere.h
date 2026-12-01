#ifndef SPHERE_H
#define SPHERE_H

#include "material.h"

struct sphere {
    vec3 center;
    double radius;
    material* mat;

    sphere(vec3 c, double r, material* m) {
        center = c;
        radius = r;
        mat = m;
    }
};

std::vector<sphere*> world;

bool hit_sphere(sphere* s, ray r, double t_min, double t_max, hit_record& rec) {
    vec3 oc = s->center - r.origin;
    double a = length_squared(r.direction);
    double h = dot(r.direction, oc);
    double c = length_squared(oc) - s->radius * s->radius;

    double discriminant = h * h - a * c;
    if (discriminant < 0)
        return false;

    double root = (h - sqrt(discriminant)) / a;
    if (root <= t_min || root >= t_max) {
        root = (h + sqrt(discriminant)) / a;
        if (root <= t_min || root >= t_max)
            return false;
    }

    rec.t = root;
    rec.p = ray_at(r, root);
    vec3 outward_normal = (rec.p - s->center) / s->radius;

    if (dot(r.direction, outward_normal) < 0) {
        rec.front_face = true;
        rec.normal = outward_normal;
    } else {
        rec.front_face = false;
        rec.normal = -outward_normal;
    }
    rec.mat = s->mat;
    return true;
}

bool hit_list(ray r, double t_min, double t_max, hit_record& rec) {
    bool hit_anything = false;
    double closest = t_max;

    for (int i = 0; i < (int)world.size(); i++) {
        if (hit_sphere(world[i], r, t_min, closest, rec)) {
            hit_anything = true;
            closest = rec.t;
        }
    }
    return hit_anything;
}

#endif
