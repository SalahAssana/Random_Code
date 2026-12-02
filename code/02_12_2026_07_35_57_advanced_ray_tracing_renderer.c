#include <stdio.h>
#include <math.h>
#include "raytracer.h"

// Structure to represent a 3D point
typedef struct {
    float x;
    float y;
    float z;
} vec3;

// Structure to represent a color
typedef struct {
    float r;
    float g;
    float b;
} color;

// Function to calculate the intersection of a ray and a sphere
int intersect_sphere(vec3 origin, vec3 direction, float radius, vec3 center, vec3 *intersection) {
    vec3 L = subtract_vectors(subtract_vectors(center, origin), direction);
    float tca = dot_product(L, L);
    if (tca > radius * radius) return 0;
    float dL = 2.0f * dot_product(L, origin);
    float c = dot_product(L, L) - tca;
    if (c < 0) {
        return 0;
    }
    float h = sqrt(c);
    float a1 = (-dL - h) / 2.0f;
    float a2 = (-dL + h) / 2.0f;
    if (a1 > a2) swap(&a1, &a2);
    *intersection = add_vectors(origin, scale_vector(direction, a1));
    return 1;
}

// Function to calculate the intersection of a ray and a plane
int intersect_plane(vec3 origin, vec3 direction, vec3 normal, float d, vec3 *intersection) {
    float denominator = dot_product(direction, normal);
    if (fabs(denominator) < 0.001f) return 0;
    float t = (d - dot_product(origin, normal)) / denominator;
    if (t > 0) {
        *intersection = add_vectors(origin, scale_vector(direction, t));
        return 1;
    }
    return 0;
}

// Function to calculate the intersection of a ray and a box
int intersect_box(vec3 origin, vec3 direction, vec3 min, vec3 max, vec3 *intersection) {
    int hit = 0;
    float tmin = INFINITY, tmax = -INFINITY;
    for (int i = 0; i < 3; i++) {
        float t1 = (min[i] - origin[i]) / direction[i];
        float t2 = (max[i] - origin[i]) / direction[i];
        if (t1 > t2) swap(&t1, &t2);
        tmin = fmin(tmin, t1);
        tmax = fmax(tmax, t2);
    }
    if (tmax < tmin) return 0;
    *intersection = add_vectors(origin, scale_vector(direction, tmin));
    return 1;
}

// Function to calculate the color of a point based on lighting
color get_color(vec3 position, vec3 normal, vec3 light_position, float ambient, float diffuse, float specular, float shininess) {
    color result = {0.0f, 0.0f, 0.0f};
    vec3 L = subtract_vectors(light_position, position);
    float distance = sqrt(dot_product(L, L));
    if (distance > 0) {
        float intensity = diffuse * fmin(1.0f, dot_product(normal, normalize_vector(L)) / distance);
        result.r += ambient + intensity;
        result.g += ambient + intensity;
        result.b += ambient + intensity;
    }
    return result;
}

// Function to render the scene
void render_scene(vec3 camera_position, vec3 camera_direction, float *pixels) {
    for (int y = 0; y < 512; y++) {
        for (int x = 0; x < 512; x++) {
            vec3 ray_origin = add_vectors(camera_position, scale_vector(camera_direction, -100.0f));
            vec3 ray_direction = normalize_vector(subtract_vectors({x * 2.5f - 125.0f, y * 2.5f - 125.0f, 0}, ray_origin));
            int hit = 0;
            vec3 intersection;
            if (intersect_sphere(ray_origin, ray_direction, 1.0f, {0.0f, 0.0f, 0.0f}, &intersection)) {
                color c = get_color(intersection, {0.0f, 0.0f, 1.0f}, {2.0f, 2.0f, 2.0f}, 0.5f, 0.8f, 0.4f, 50.0f);
                pixels[y * 512 * 3 + x * 3] = c.r;
                pixels[y * 512 * 3 + x * 3 + 1] = c.g;
                pixels[y * 512 * 3 + x * 3 + 2] = c.b;
            } else if (intersect_plane(ray_origin, ray_direction, {0.0f, 0.0f, 1.0f}, 0.0f, &intersection)) {
                color c = get_color(intersection, {0.0f, 0.0f, 1.0f}, {2.0f, 2.0f, 2.0f}, 0.5f, 0.8f, 0.4f, 50.0f);
                pixels[y * 512 * 3 + x * 3] = c.r;
                pixels[y * 512 * 3 + x * 3 + 1] = c.g;
                pixels[y * 512 * 3 + x * 3 + 2] = c.b;
            } else if (intersect_box(ray_origin, ray_direction, {-5.0f, -5.0f, -10.0f}, {5.0f, 5.0f, 0.0f}, &intersection)) {
                color c = get_color(intersection, {0.0f, 0.0f, 1.0f}, {2.0f, 2.0f, 2.0f}, 0.5f, 0.8f, 0.4f, 50.0f);
                pixels[y * 512 * 3 + x * 3] = c.r;
                pixels[y * 512 * 3 + x * 3 + 1] = c.g;
                pixels[y * 512 * 3 + x * 3 + 2] = c.b;
            }
        }
    }
}

// Function to main
int main() {
    float pixels[512 * 512 * 3];
    vec3 camera_position = {0.0f, 0.0f, -10.0f};
    vec3 camera_direction = normalize_vector({0.0f, 0.0f, 1.0f});
    render_scene(camera_position, camera_direction, pixels);
    return 0;
}