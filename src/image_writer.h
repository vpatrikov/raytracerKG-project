#ifndef IMAGE_WRITER_H
#define IMAGE_WRITER_H

#include "vec3.h"

#include <cstdio>

double linear_to_gamma(double x) {
    if (x > 0)
        return sqrt(x);
    return 0;
}

unsigned char to_byte(double x, bool gamma) {
    if (std::isnan(x)) x = 0;
    if (gamma) x = linear_to_gamma(x);
    if (x < 0) x = 0;
    if (x > 0.999) x = 0.999;
    return (unsigned char)(256 * x);
}

std::vector<unsigned char> to_rgb(std::vector<vec3>& pixels, bool gamma) {
    std::vector<unsigned char> rgb;
    for (int i = 0; i < (int)pixels.size(); i++) {
        rgb.push_back(to_byte(pixels[i].x, gamma));
        rgb.push_back(to_byte(pixels[i].y, gamma));
        rgb.push_back(to_byte(pixels[i].z, gamma));
    }
    return rgb;
}

bool write_ppm(std::string path, int w, int h, std::vector<unsigned char>& rgb) {
    FILE* f = fopen(path.c_str(), "wb");
    if (f == NULL)
        return false;
    fprintf(f, "P6\n%d %d\n255\n", w, h);
    fwrite(rgb.data(), 1, rgb.size(), f);
    fclose(f);
    return true;
}

unsigned int crc32(std::vector<unsigned char>& data) {
    unsigned int crc = 0xFFFFFFFF;
    for (int i = 0; i < (int)data.size(); i++) {
        crc = crc ^ data[i];
        for (int k = 0; k < 8; k++) {
            if (crc & 1)
                crc = (crc >> 1) ^ 0xEDB88320;
            else
                crc = crc >> 1;
        }
    }
    return crc ^ 0xFFFFFFFF;
}

void add_u32(std::vector<unsigned char>& out, unsigned int v) {
    out.push_back((v >> 24) & 255);
    out.push_back((v >> 16) & 255);
    out.push_back((v >> 8) & 255);
    out.push_back(v & 255);
}

void add_chunk(std::vector<unsigned char>& out, std::string name, std::vector<unsigned char>& data) {
    add_u32(out, data.size());
    std::vector<unsigned char> body;
    for (int i = 0; i < 4; i++)
        body.push_back(name[i]);
    for (int i = 0; i < (int)data.size(); i++)
        body.push_back(data[i]);
    for (int i = 0; i < (int)body.size(); i++)
        out.push_back(body[i]);
    add_u32(out, crc32(body));
}

bool write_png(std::string path, int w, int h, std::vector<unsigned char>& rgb) {
    std::vector<unsigned char> raw;
    for (int y = 0; y < h; y++) {
        raw.push_back(0);
        for (int x = 0; x < w * 3; x++)
            raw.push_back(rgb[y * w * 3 + x]);
    }

    std::vector<unsigned char> z;
    z.push_back(0x78);
    z.push_back(0x01);
    int pos = 0;
    int total = raw.size();
    while (pos < total) {
        int n = total - pos;
        if (n > 65535)
            n = 65535;
        if (pos + n == total)
            z.push_back(1);
        else
            z.push_back(0);
        int n_check = 65535 - n;
        z.push_back(n & 255);
        z.push_back((n >> 8) & 255);
        z.push_back(n_check & 255);
        z.push_back((n_check >> 8) & 255);
        for (int i = 0; i < n; i++)
            z.push_back(raw[pos + i]);
        pos += n;
    }
    unsigned int a = 1, b = 0;
    for (int i = 0; i < total; i++) {
        a = (a + raw[i]) % 65521;
        b = (b + a) % 65521;
    }
    add_u32(z, (b << 16) | a);

    std::vector<unsigned char> png;
    unsigned char signature[8] = {137, 'P', 'N', 'G', 13, 10, 26, 10};
    for (int i = 0; i < 8; i++)
        png.push_back(signature[i]);

    std::vector<unsigned char> header;
    add_u32(header, w);
    add_u32(header, h);
    header.push_back(8);
    header.push_back(2);
    header.push_back(0);
    header.push_back(0);
    header.push_back(0);
    std::vector<unsigned char> empty;
    add_chunk(png, "IHDR", header);
    add_chunk(png, "IDAT", z);
    add_chunk(png, "IEND", empty);

    FILE* f = fopen(path.c_str(), "wb");
    if (f == NULL)
        return false;
    fwrite(png.data(), 1, png.size(), f);
    fclose(f);
    return true;
}

bool write_image(std::string path, int w, int h, std::vector<vec3>& pixels, bool gamma) {
    std::vector<unsigned char> rgb = to_rgb(pixels, gamma);
    if (path.size() >= 4 && path.substr(path.size() - 4) == ".ppm")
        return write_ppm(path, w, h, rgb);
    return write_png(path, w, h, rgb);
}

#endif
