#include <stddef.h>
#include <stdint.h>

#include "limine.h"

__attribute__((used, section(".limine_requests_start")))
static volatile uint64_t request_start_marker[] = {
    LIMINE_COMMON_MAGIC
};

__attribute__((used, section(".limine_requests")))
static volatile uint64_t base_revision[3] = {
    0xf9562b2d5c95a6c8,
    0x6a7b384944536bdc,
    3
};

__attribute__((used, section(".limine_requests")))
static volatile struct limine_framebuffer_request framebuffer_request = {
    .id = {
        0x9d5827dcd881dd75,
        0xa3148604f6fab11b,
        0x0a1c1a3b4c5d6e7f,
        0x1122334455667788
    },
    .revision = 0,
    .response = NULL
};

__attribute__((used, section(".limine_requests_end")))
static volatile uint64_t request_end_marker[] = {
    0xadc0e0531bb10d03,
    0x9572709f31764c62
};

struct glyph {
    char character;
    uint8_t rows[7];
};

static const struct glyph font[] = {
    { 'A', { 14, 17, 17, 31, 17, 17, 17 } },
    { 'B', { 30, 17, 17, 30, 17, 17, 30 } },
    { 'E', { 31, 16, 16, 30, 16, 16, 31 } },
    { 'G', { 14, 17, 16, 23, 17, 17, 15 } },
    { 'O', { 14, 17, 17, 17, 17, 17, 14 } },
    { 'S', { 15, 16, 16, 14, 1, 1, 30 } },
    { 'T', { 31, 4, 4, 4, 4, 4, 4 } },
    { 'U', { 17, 17, 17, 17, 17, 17, 14 } },
    { ' ', { 0, 0, 0, 0, 0, 0, 0 } }
};

static uint32_t channel(uint8_t value, uint8_t size, uint8_t shift) {
    if (size == 0 || size > 8) {
        return 0;
    }

    const uint32_t maximum = (1u << size) - 1u;
    return ((uint32_t)value * maximum / 255u) << shift;
}

static void put_pixel(
    struct limine_framebuffer *framebuffer,
    uint64_t x,
    uint64_t y,
    uint8_t red,
    uint8_t green,
    uint8_t blue
) {
    if (x >= framebuffer->width || y >= framebuffer->height) {
        return;
    }

    const uint32_t pixel =
        channel(red, framebuffer->red_mask_size, framebuffer->red_mask_shift) |
        channel(green, framebuffer->green_mask_size, framebuffer->green_mask_shift) |
        channel(blue, framebuffer->blue_mask_size, framebuffer->blue_mask_shift);

    volatile uint32_t *row =
        (volatile uint32_t *)((uintptr_t)framebuffer->address + y * framebuffer->pitch);
    row[x] = pixel;
}

static const struct glyph *find_glyph(char character) {
    for (size_t i = 0; i < sizeof(font) / sizeof(font[0]); ++i) {
        if (font[i].character == character) {
            return &font[i];
        }
    }

    return &font[sizeof(font) / sizeof(font[0]) - 1];
}

static void draw_text(
    struct limine_framebuffer *framebuffer,
    uint64_t x,
    uint64_t y,
    const char *text,
    uint32_t scale
) {
    while (*text != '\0') {
        const struct glyph *glyph = find_glyph(*text++);

        for (uint32_t row = 0; row < 7; ++row) {
            for (uint32_t column = 0; column < 5; ++column) {
                if ((glyph->rows[row] & (1u << (4u - column))) == 0) {
                    continue;
                }

                for (uint32_t sy = 0; sy < scale; ++sy) {
                    for (uint32_t sx = 0; sx < scale; ++sx) {
                        put_pixel(
                            framebuffer,
                            x + column * scale + sx,
                            y + row * scale + sy,
                            245, 245, 242
                        );
                    }
                }
            }
        }

        x += 6 * scale;
    }
}

static void clear_framebuffer(struct limine_framebuffer *framebuffer) {
    for (uint64_t y = 0; y < framebuffer->height; ++y) {
        for (uint64_t x = 0; x < framebuffer->width; ++x) {
            put_pixel(framebuffer, x, y, 24, 24, 24);
        }
    }
}

static void halt(void) {
    for (;;) {
        __asm__ volatile ("cli; hlt");
    }
}

void kmain(void) {
    if (base_revision[2] != 0 ||
        framebuffer_request.response == NULL ||
        framebuffer_request.response->framebuffer_count == 0) {
        halt();
    }

    struct limine_framebuffer *framebuffer =
        framebuffer_request.response->framebuffers[0];

    if (framebuffer == NULL || framebuffer->address == NULL ||
        framebuffer->bpp != 32 || framebuffer->memory_model != 1) {
        halt();
    }

    clear_framebuffer(framebuffer);

    for (uint64_t y = 0; y < framebuffer->height; ++y) {
        put_pixel(framebuffer, 0, y, 232, 117, 50);
        put_pixel(framebuffer, 1, y, 232, 117, 50);
        put_pixel(framebuffer, 2, y, 232, 117, 50);
        put_pixel(framebuffer, 3, y, 232, 117, 50);
    }

    const uint64_t text_width = 11u * 6u * 4u;
    const uint64_t x = framebuffer->width > text_width
        ? (framebuffer->width - text_width) / 2u
        : 16u;
    const uint64_t y = framebuffer->height / 2u - 14u;

    draw_text(framebuffer, x, y, "BAGUETTE OS", 4);
    halt();
}
