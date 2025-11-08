#include <cstdint>
#include <cmath>
#include <vector>
#include <algorithm>

// extern "C" prevents name mangling for Python ctypes
extern "C" {
    void blur_faces(uint8_t* img, int width, int height, int channels,
                    int* face_coords, int num_faces) {
        int kernel_size = 25; // blur intensity (odd number)
        int half = kernel_size / 2;

        for (int f = 0; f < num_faces; ++f) {
            int x = face_coords[f * 4];
            int y = face_coords[f * 4 + 1];
            int w = face_coords[f * 4 + 2];
            int h = face_coords[f * 4 + 3];

            // Clamp to image boundaries
            x = std::max(0, x);
            y = std::max(0, y);
            w = std::min(w, width - x);
            h = std::min(h, height - y);

            // Apply simple box blur over the region
            for (int yy = y; yy < y + h; ++yy) {
                for (int xx = x; xx < x + w; ++xx) {
                    int r_sum = 0, g_sum = 0, b_sum = 0;
                    int count = 0;

                    for (int ky = -half; ky <= half; ++ky) {
                        for (int kx = -half; kx <= half; ++kx) {
                            int nx = xx + kx;
                            int ny = yy + ky;
                            if (nx >= 0 && nx < width && ny >= 0 && ny < height) {
                                int idx = (ny * width + nx) * channels;
                                b_sum += img[idx + 0];
                                g_sum += img[idx + 1];
                                r_sum += img[idx + 2];
                                count++;
                            }
                        }
                    }

                    int idx = (yy * width + xx) * channels;
                    img[idx + 0] = b_sum / count;
                    img[idx + 1] = g_sum / count;
                    img[idx + 2] = r_sum / count;
                }
            }
        }
    }
}
