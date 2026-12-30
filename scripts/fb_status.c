#include <fcntl.h>
#include <linux/fb.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <unistd.h>

static uint16_t rgb565(uint8_t r, uint8_t g, uint8_t b)
{
    return (uint16_t)(((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3));
}

int main(int argc, char **argv)
{
    int fill_bars = (argc > 1 && strcmp(argv[1], "--bars") == 0);
    int fd = open("/dev/fb0", O_RDWR);
    if (fd < 0) {
        perror("open /dev/fb0");
        return 1;
    }

    struct fb_var_screeninfo vinfo;
    struct fb_fix_screeninfo finfo;
    if (ioctl(fd, FBIOGET_VSCREENINFO, &vinfo) < 0 ||
        ioctl(fd, FBIOGET_FSCREENINFO, &finfo) < 0) {
        perror("fb ioctl");
        close(fd);
        return 1;
    }

    printf("fb0: %ux%u, %u bpp, line_len=%u, smem_len=%u\n",
           vinfo.xres, vinfo.yres, vinfo.bits_per_pixel,
           finfo.line_length, finfo.smem_len);

    if (vinfo.bits_per_pixel != 16) {
        close(fd);
        return 0;
    }

    size_t row_bytes = finfo.line_length;
    uint16_t *row = malloc(row_bytes);
    if (!row) {
        close(fd);
        return 1;
    }

    uint32_t bar_height = fill_bars ? vinfo.yres : 4;
    if (bar_height > vinfo.yres)
        bar_height = vinfo.yres;

    const uint16_t palette[6] = {
        rgb565(255, 64, 64),
        rgb565(255, 192, 0),
        rgb565(64, 220, 64),
        rgb565(0, 200, 220),
        rgb565(64, 128, 255),
        rgb565(220, 80, 220),
    };

    for (uint32_t x = 0; x < vinfo.xres; x++) {
        uint32_t idx = (x * 6) / vinfo.xres;
        if (idx > 5) idx = 5;
        row[x] = palette[idx];
    }

    for (uint32_t y = 0; y < bar_height; y++) {
        if (lseek(fd, (off_t)y * row_bytes, SEEK_SET) < 0)
            break;
        if (write(fd, row, vinfo.xres * 2) < 0)
            break;
    }

    free(row);
    close(fd);
    return 0;
}
