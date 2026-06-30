#include "kiwi/kiwi.h"

#include <assert.h>
#include <string.h>

void kiwi_reader_init(kiwi_reader_t * _reader, const uint8_t * _data, size_t _size)
{
    assert(_reader != NULL);
    assert(_data != NULL || _size == 0);

    _reader->data = _data;
    _reader->size = _size;
    _reader->offset = 0;
}

int kiwi_reader_eof(const kiwi_reader_t * _reader)
{
    assert(_reader != NULL);

    return _reader->offset >= _reader->size ? 1 : 0;
}

size_t kiwi_reader_offset(const kiwi_reader_t * _reader)
{
    assert(_reader != NULL);

    return _reader->offset;
}

uint8_t kiwi_reader_read_u8(kiwi_reader_t * _reader)
{
    assert(_reader != NULL);
    assert(_reader->offset <= _reader->size);
    assert(1 <= _reader->size - _reader->offset);

    return _reader->data[_reader->offset++];
}

uint32_t kiwi_reader_read_var_uint32(kiwi_reader_t * _reader)
{
    assert(_reader != NULL);

    uint32_t value = 0;
    uint32_t shift = 0;

    for(;;)
    {
        const uint8_t byte = kiwi_reader_read_u8(_reader);

        value |= (uint32_t)(byte & 0x7f) << shift;
        if((byte & 0x80) == 0)
        {
            return value;
        }

        shift += 7;
        assert(shift < 35);
    }
}

int32_t kiwi_reader_read_var_int32(kiwi_reader_t * _reader)
{
    assert(_reader != NULL);

    const uint32_t value = kiwi_reader_read_var_uint32(_reader);

    return (value & 1u) != 0u ? ~(int32_t)(value >> 1) : (int32_t)(value >> 1);
}

uint64_t kiwi_reader_read_var_uint64(kiwi_reader_t * _reader)
{
    assert(_reader != NULL);

    uint64_t value = 0;
    uint32_t shift = 0;

    for(;;)
    {
        const uint8_t byte = kiwi_reader_read_u8(_reader);

        value |= (uint64_t)(byte & 0x7f) << shift;
        if((byte & 0x80) == 0)
        {
            return value;
        }

        shift += 7;
        assert(shift < 63);
    }
}

int64_t kiwi_reader_read_var_int64(kiwi_reader_t * _reader)
{
    assert(_reader != NULL);

    const uint64_t value = kiwi_reader_read_var_uint64(_reader);

    return (value & 1ull) != 0ull ? ~(int64_t)(value >> 1) : (int64_t)(value >> 1);
}

float kiwi_reader_read_var_float(kiwi_reader_t * _reader)
{
    assert(_reader != NULL);
    assert(_reader->offset <= _reader->size);
    assert(1 <= _reader->size - _reader->offset);

    const uint8_t first = _reader->data[_reader->offset];
    if(first == 0)
    {
        ++_reader->offset;
        return 0.0f;
    }

    assert(4 <= _reader->size - _reader->offset);

    uint32_t encoded = (uint32_t)_reader->data[_reader->offset] |
        ((uint32_t)_reader->data[_reader->offset + 1] << 8) |
        ((uint32_t)_reader->data[_reader->offset + 2] << 16) |
        ((uint32_t)_reader->data[_reader->offset + 3] << 24);
    _reader->offset += 4;
    encoded = (encoded << 23) | (encoded >> 9);

    float value = 0.0f;
    memcpy(&value, &encoded, sizeof(value));

    return value;
}

uint32_t kiwi_reader_read_utf8_codepoint(kiwi_reader_t * _reader)
{
    assert(_reader != NULL);

    const uint8_t first = kiwi_reader_read_u8(_reader);

    if(first < 0x80)
    {
        return first;
    }

    const uint8_t second = kiwi_reader_read_u8(_reader);

    if(first < 0xe0)
    {
        return ((uint32_t)(first & 0x1f) << 6) | (uint32_t)(second & 0x3f);
    }

    const uint8_t third = kiwi_reader_read_u8(_reader);

    if(first < 0xf0)
    {
        return ((uint32_t)(first & 0x0f) << 12) |
            ((uint32_t)(second & 0x3f) << 6) |
            (uint32_t)(third & 0x3f);
    }

    const uint8_t fourth = kiwi_reader_read_u8(_reader);

    return ((uint32_t)(first & 0x07) << 18) |
        ((uint32_t)(second & 0x3f) << 12) |
        ((uint32_t)(third & 0x3f) << 6) |
        (uint32_t)(fourth & 0x3f);
}

const uint8_t * kiwi_reader_read_bytes(kiwi_reader_t * _reader, size_t _size)
{
    assert(_reader != NULL);
    assert(_reader->offset <= _reader->size);
    assert(_size <= _reader->size - _reader->offset);

    const uint8_t * data = _reader->data + _reader->offset;
    _reader->offset += _size;

    return data;
}

const uint8_t * kiwi_reader_read_byte_array(kiwi_reader_t * _reader, uint32_t * const _size)
{
    assert(_reader != NULL);
    assert(_size != NULL);

    const uint32_t size = kiwi_reader_read_var_uint32(_reader);
    const uint8_t * data = kiwi_reader_read_bytes(_reader, size);
    *_size = size;

    return data;
}
