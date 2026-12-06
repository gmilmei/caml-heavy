#ifndef CAML_SHA256_H
#define CAML_SHA256_H
#include <stddef.h>
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif

struct caml_sha256 {
    uint32_t state[8];
    uint64_t bits;
    unsigned char block[64];
    size_t used;
};
void caml_sha256_init(struct caml_sha256 *context);
void caml_sha256_update(struct caml_sha256 *context, const void *data, size_t size);
void caml_sha256_final(struct caml_sha256 *context, unsigned char digest[32]);
void caml_sha256_hex(const unsigned char digest[32], char hex[65]);
#ifdef __cplusplus
}
#endif
#endif
