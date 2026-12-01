#ifndef BVH_H
#define BVH_H

#include "sphere.h"

#include <algorithm>

struct aabb {
    vec3 minimum;
    vec3 maximum;
};

aabb sphere_box(sphere* s) {
    vec3 rv(s->radius, s->radius, s->radius);
    aabb box;
    box.minimum = s->center - rv;
    box.maximum = s->center + rv;
    return box;
}

aabb surrounding_box(aabb a, aabb b) {
    aabb box;
    box.minimum = vec3(fmin(a.minimum.x, b.minimum.x), fmin(a.minimum.y, b.minimum.y), fmin(a.minimum.z, b.minimum.z));
    box.maximum = vec3(fmax(a.maximum.x, b.maximum.x), fmax(a.maximum.y, b.maximum.y), fmax(a.maximum.z, b.maximum.z));
    return box;
}

bool hit_box(aabb box, ray r, double t_min, double t_max) {
    for (int axis = 0; axis < 3; axis++) {
        double inv_d = 1.0 / get(r.direction, axis);
        double t0 = (get(box.minimum, axis) - get(r.origin, axis)) * inv_d;
        double t1 = (get(box.maximum, axis) - get(r.origin, axis)) * inv_d;
        if (inv_d < 0) {
            double tmp = t0;
            t0 = t1;
            t1 = tmp;
        }
        if (t0 > t_min) t_min = t0;
        if (t1 < t_max) t_max = t1;
        if (t_max <= t_min)
            return false;
    }
    return true;
}

int longest_axis(aabb box) {
    double dx = box.maximum.x - box.minimum.x;
    double dy = box.maximum.y - box.minimum.y;
    double dz = box.maximum.z - box.minimum.z;
    if (dx > dy && dx > dz) return 0;
    if (dy > dz) return 1;
    return 2;
}

bool compare_x(sphere* a, sphere* b) { return a->center.x - a->radius < b->center.x - b->radius; }
bool compare_y(sphere* a, sphere* b) { return a->center.y - a->radius < b->center.y - b->radius; }
bool compare_z(sphere* a, sphere* b) { return a->center.z - a->radius < b->center.z - b->radius; }

struct bvh_node {
    aabb box;
    bvh_node* left;
    bvh_node* right;
    sphere* object;
};

bvh_node* build_bvh(std::vector<sphere*>& spheres, int start, int end) {
    bvh_node* node = new bvh_node();

    node->box = sphere_box(spheres[start]);
    for (int i = start + 1; i < end; i++)
        node->box = surrounding_box(node->box, sphere_box(spheres[i]));

    if (end - start == 1) {
        node->object = spheres[start];
        node->left = NULL;
        node->right = NULL;
        return node;
    }

    int axis = longest_axis(node->box);
    if (axis == 0) std::sort(spheres.begin() + start, spheres.begin() + end, compare_x);
    if (axis == 1) std::sort(spheres.begin() + start, spheres.begin() + end, compare_y);
    if (axis == 2) std::sort(spheres.begin() + start, spheres.begin() + end, compare_z);

    int mid = start + (end - start) / 2;
    node->object = NULL;
    node->left = build_bvh(spheres, start, mid);
    node->right = build_bvh(spheres, mid, end);
    return node;
}

bool hit_bvh(bvh_node* node, ray r, double t_min, double t_max, hit_record& rec) {
    if (node->object != NULL)
        return hit_sphere(node->object, r, t_min, t_max, rec);

    if (!hit_box(node->box, r, t_min, t_max))
        return false;

    bool hit_left = hit_bvh(node->left, r, t_min, t_max, rec);
    if (hit_left)
        t_max = rec.t;
    bool hit_right = hit_bvh(node->right, r, t_min, t_max, rec);

    return hit_left || hit_right;
}

bvh_node* tree = NULL;

bool hit_world(ray r, double t_min, double t_max, hit_record& rec) {
    if (tree != NULL)
        return hit_bvh(tree, r, t_min, t_max, rec);
    return hit_list(r, t_min, t_max, rec);
}

#endif
