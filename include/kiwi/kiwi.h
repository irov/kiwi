#pragma once

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct kiwi_reader_t
{
    const uint8_t * data;
    size_t size;
    size_t offset;
} kiwi_reader_t;

void kiwi_reader_init(kiwi_reader_t * _reader, const uint8_t * _data, size_t _size);
int kiwi_reader_eof(const kiwi_reader_t * _reader);
size_t kiwi_reader_offset(const kiwi_reader_t * _reader);

uint8_t kiwi_reader_read_u8(kiwi_reader_t * _reader);
uint32_t kiwi_reader_read_var_uint32(kiwi_reader_t * _reader);
int32_t kiwi_reader_read_var_int32(kiwi_reader_t * _reader);
uint64_t kiwi_reader_read_var_uint64(kiwi_reader_t * _reader);
int64_t kiwi_reader_read_var_int64(kiwi_reader_t * _reader);
float kiwi_reader_read_var_float(kiwi_reader_t * _reader);
uint32_t kiwi_reader_read_utf8_codepoint(kiwi_reader_t * _reader);
const uint8_t * kiwi_reader_read_bytes(kiwi_reader_t * _reader, size_t _size);
const uint8_t * kiwi_reader_read_byte_array(kiwi_reader_t * _reader, uint32_t * const _size);

#ifdef __cplusplus
}
#endif
