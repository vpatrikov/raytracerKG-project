#ifndef VEC3_H
#define VEC3_H

#include "common.h"

struct vec3 {
    double x, y, z;

    vec3() {
        x = 0;
        y = 0;
        z = 0;
    }

    vec3(double a, double b, double c) {
        x = a;
        y = b;
        z = c;
    }
};

vec3 operator+(vec3 a, vec3 b) { return vec3(a.x + b.x, a.y + b.y, a.z + b.z); }
vec3 operator-(vec3 a, vec3 b) { return vec3(a.x - b.x, a.y - b.y, a.z - b.z); }
vec3 operator-(vec3 a) { return vec3(-a.x, -a.y, -a.z); }
vec3 operator*(vec3 a, vec3 b) { return vec3(a.x * b.x, a.y * b.y, a.z * b.z); }
vec3 operator*(double t, vec3 a) { return vec3(t * a.x, t * a.y, t * a.z); }
vec3 operator*(vec3 a, double t) { return vec3(t * a.x, t * a.y, t * a.z); }
vec3 operator/(vec3 a, double t) { return vec3(a.x / t, a.y / t, a.z / t); }

double dot(vec3 a, vec3 b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

vec3 cross(vec3 a, vec3 b) {
    return vec3(a.y * b.z - a.z * b.y,
                a.z * b.x - a.x * b.z,
                a.x * b.y - a.y * b.x);
}

double length_squared(vec3 v) {
    return v.x * v.x + v.y * v.y + v.z * v.z;
}

double length(vec3 v) {
    return sqrt(length_squared(v));
}

vec3 unit_vector(vec3 v) {
    return v / length(v);
}

double get(vec3 v, int axis) {
    if (axis == 0) return v.x;
    if (axis == 1) return v.y;
    return v.z;
}

vec3 random_unit_vector() {
    while (true) {
        vec3 p(random_between(-1, 1), random_between(-1, 1), random_between(-1, 1));
        double len2 = length_squared(p);
        if (len2 > 1e-160 && len2 <= 1)
            return p / sqrt(len2);
    }
}

vec3 random_in_unit_disk() {
    while (true) {
        vec3 p(random_between(-1, 1), random_between(-1, 1), 0);
        if (length_squared(p) < 1)
            return p;
    }
}

vec3 reflect(vec3 v, vec3 n) {
    return v - 2 * dot(v, n) * n;
}

vec3 refract(vec3 uv, vec3 n, double ratio) {
    double cos_theta = fmin(dot(-uv, n), 1.0);
    vec3 r_perp = ratio * (uv + cos_theta * n);
    vec3 r_parallel = -sqrt(fabs(1.0 - length_squared(r_perp))) * n;
    return r_perp + r_parallel;
}

struct ray {
    vec3 origin;
    vec3 direction;

    ray() {}

    ray(vec3 o, vec3 d) {
        origin = o;
        direction = d;
    }
};

vec3 ray_at(ray r, double t) {
    return r.origin + t * r.direction;
}

#endif
