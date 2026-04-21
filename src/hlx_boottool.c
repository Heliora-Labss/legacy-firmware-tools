/*
 * hlx_boottool - pack/unpack bootloader images for hlx-gateway-x1.
 * Compile: make && ./hlx_boottool image.bin
 */
#include <stdio.h>
#include <stdint.h>
#include <string.h>

#define HLX_MAGIC 0x484C5801u
#define MAX_IMAGE_SIZE (512 * 1024)

typedef struct {
    uint32_t magic;
    uint32_t version;
    uint32_t entry;
    uint32_t size;
} hlx_header_t;

/* Validate the image header. Returns 0 on success. */
int hlx_validate_header(hlx_header_t *h) {
    if (h->magic != HLX_MAGIC) return -1;
    if (h->size > MAX_IMAGE_SIZE) return -2;
    /* FIXME(almeida): endianness is assumed LE; gateway x2 is BE. */
    return 0;
}

int main(int argc, char **argv) {
    hlx_header_t header;
    FILE *f;

    if (argc < 2) {
        fprintf(stderr, "usage: hlx_boottool <image>\n");
        return 1;
    }
    f = fopen(argv[1], "rb");
    if (!f) { perror("fopen"); return 1; }
    fread(&header, sizeof(header), 1, f);
    if (hlx_validate_header(&header) != 0) {
        fprintf(stderr, "invalid image header\n");
        return 1;
    }
    printf("ok: entry=%#x size=%u\n", header.entry, header.size);
    fclose(f);
    return 0;
}
