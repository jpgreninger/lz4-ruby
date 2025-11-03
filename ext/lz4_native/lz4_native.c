/*
 * LZ4 Native Ruby Extension
 * Provides complete bindings for lz4.h, lz4hc.h, and lz4frame.h
 */

#include "ruby.h"
#include "lz4.h"
#include "lz4hc.h"
#include "lz4frame.h"
#include <string.h>

/* Module and class definitions */
static VALUE mLZ4Native;
static VALUE mLZ4;
static VALUE mLZ4HC;
static VALUE mLZ4Frame;
static VALUE eLZ4Error;
static VALUE eLZ4CompressionError;
static VALUE eLZ4DecompressionError;
static VALUE eLZ4FrameError;

/*
 * ============================================================================
 * LZ4 Basic Functions (lz4.h)
 * ============================================================================
 */

/*
 * call-seq:
 *   LZ4.compress_default(source) -> compressed_string
 *
 * Compresses source data using default LZ4 compression.
 * Returns compressed data as a binary string.
 */
static VALUE
lz4_compress_default_wrapper(VALUE self, VALUE source)
{
    Check_Type(source, T_STRING);

    const char* src = RSTRING_PTR(source);
    int src_size = (int)RSTRING_LEN(source);

    if (src_size > LZ4_MAX_INPUT_SIZE) {
        rb_raise(eLZ4CompressionError, "Input size exceeds LZ4_MAX_INPUT_SIZE");
    }

    int max_dst_size = LZ4_compressBound(src_size);
    if (max_dst_size == 0) {
        rb_raise(eLZ4CompressionError, "Invalid input size");
    }

    VALUE result = rb_str_buf_new(max_dst_size);
    char* dst = RSTRING_PTR(result);

    int compressed_size = LZ4_compress_default(src, dst, src_size, max_dst_size);

    if (compressed_size <= 0) {
        rb_raise(eLZ4CompressionError, "Compression failed");
    }

    rb_str_set_len(result, compressed_size);
    return result;
}

/*
 * call-seq:
 *   LZ4.decompress_safe(source, max_size) -> decompressed_string
 *
 * Decompresses LZ4 compressed data safely.
 * max_size must be >= actual decompressed size.
 */
static VALUE
lz4_decompress_safe_wrapper(VALUE self, VALUE source, VALUE max_size)
{
    Check_Type(source, T_STRING);
    Check_Type(max_size, T_FIXNUM);

    const char* src = RSTRING_PTR(source);
    int src_size = (int)RSTRING_LEN(source);
    int dst_capacity = NUM2INT(max_size);

    if (dst_capacity <= 0) {
        rb_raise(eLZ4DecompressionError, "Invalid max_size");
    }

    VALUE result = rb_str_buf_new(dst_capacity);
    char* dst = RSTRING_PTR(result);

    int decompressed_size = LZ4_decompress_safe(src, dst, src_size, dst_capacity);

    if (decompressed_size < 0) {
        rb_raise(eLZ4DecompressionError, "Decompression failed - possibly corrupt data");
    }

    rb_str_set_len(result, decompressed_size);
    return result;
}

/*
 * call-seq:
 *   LZ4.compress_bound(input_size) -> max_compressed_size
 *
 * Returns maximum compressed size for given input size.
 */
static VALUE
lz4_compress_bound_wrapper(VALUE self, VALUE input_size)
{
    Check_Type(input_size, T_FIXNUM);
    int size = NUM2INT(input_size);
    int bound = LZ4_compressBound(size);
    return INT2NUM(bound);
}

/*
 * call-seq:
 *   LZ4.compress_fast(source, acceleration) -> compressed_string
 *
 * Compresses with acceleration factor (higher = faster, less compression).
 */
static VALUE
lz4_compress_fast_wrapper(VALUE self, VALUE source, VALUE acceleration)
{
    Check_Type(source, T_STRING);
    Check_Type(acceleration, T_FIXNUM);

    const char* src = RSTRING_PTR(source);
    int src_size = (int)RSTRING_LEN(source);
    int accel = NUM2INT(acceleration);

    int max_dst_size = LZ4_compressBound(src_size);
    VALUE result = rb_str_buf_new(max_dst_size);
    char* dst = RSTRING_PTR(result);

    int compressed_size = LZ4_compress_fast(src, dst, src_size, max_dst_size, accel);

    if (compressed_size <= 0) {
        rb_raise(eLZ4CompressionError, "Compression failed");
    }

    rb_str_set_len(result, compressed_size);
    return result;
}

/*
 * call-seq:
 *   LZ4.version_number -> integer
 *
 * Returns the LZ4 library version number.
 */
static VALUE
lz4_version_number_wrapper(VALUE self)
{
    return INT2NUM(LZ4_versionNumber());
}

/*
 * call-seq:
 *   LZ4.version_string -> string
 *
 * Returns the LZ4 library version string.
 */
static VALUE
lz4_version_string_wrapper(VALUE self)
{
    return rb_str_new_cstr(LZ4_versionString());
}

/*
 * ============================================================================
 * LZ4 HC Functions (lz4hc.h)
 * ============================================================================
 */

/*
 * call-seq:
 *   LZ4HC.compress(source, compression_level = 9) -> compressed_string
 *
 * Compresses using high-compression mode.
 * compression_level: 1-12 (default 9), higher = better compression, slower.
 */
static VALUE
lz4hc_compress_wrapper(int argc, VALUE *argv, VALUE self)
{
    VALUE source, level;
    rb_scan_args(argc, argv, "11", &source, &level);

    Check_Type(source, T_STRING);
    int compression_level = NIL_P(level) ? LZ4HC_CLEVEL_DEFAULT : NUM2INT(level);

    if (compression_level < LZ4HC_CLEVEL_MIN) {
        compression_level = LZ4HC_CLEVEL_MIN;
    } else if (compression_level > LZ4HC_CLEVEL_MAX) {
        compression_level = LZ4HC_CLEVEL_MAX;
    }

    const char* src = RSTRING_PTR(source);
    int src_size = (int)RSTRING_LEN(source);

    int max_dst_size = LZ4_compressBound(src_size);
    VALUE result = rb_str_buf_new(max_dst_size);
    char* dst = RSTRING_PTR(result);

    int compressed_size = LZ4_compress_HC(src, dst, src_size, max_dst_size, compression_level);

    if (compressed_size <= 0) {
        rb_raise(eLZ4CompressionError, "HC compression failed");
    }

    rb_str_set_len(result, compressed_size);
    return result;
}

/*
 * call-seq:
 *   LZ4HC.sizeof_state -> integer
 *
 * Returns the size needed for HC compression state.
 */
static VALUE
lz4hc_sizeof_state_wrapper(VALUE self)
{
    return INT2NUM(LZ4_sizeofStateHC());
}

/*
 * ============================================================================
 * LZ4 Frame Functions (lz4frame.h)
 * ============================================================================
 */

/*
 * call-seq:
 *   LZ4Frame.compress_frame(source, options = {}) -> compressed_frame
 *
 * Compresses data into a complete LZ4 frame (self-contained format).
 * Options hash can include:
 *   - block_size: :max64KB, :max256KB, :max1MB, :max4MB (default :max64KB)
 *   - block_mode: :linked, :independent (default :linked)
 *   - checksum: true/false (default false)
 *   - compression_level: 0-12 (default 0 = fast mode)
 */
static VALUE
lz4frame_compress_frame_wrapper(int argc, VALUE *argv, VALUE self)
{
    VALUE source, options;
    rb_scan_args(argc, argv, "11", &source, &options);

    Check_Type(source, T_STRING);

    const char* src = RSTRING_PTR(source);
    size_t src_size = RSTRING_LEN(source);

    /* Set up preferences */
    LZ4F_preferences_t prefs;
    memset(&prefs, 0, sizeof(prefs));
    prefs.frameInfo.blockSizeID = LZ4F_max64KB;
    prefs.frameInfo.blockMode = LZ4F_blockLinked;
    prefs.frameInfo.contentChecksumFlag = LZ4F_noContentChecksum;
    prefs.compressionLevel = 0;

    /* Parse options if provided */
    if (!NIL_P(options)) {
        Check_Type(options, T_HASH);

        VALUE block_size = rb_hash_aref(options, ID2SYM(rb_intern("block_size")));
        if (!NIL_P(block_size)) {
            ID bs_id = SYM2ID(block_size);
            if (bs_id == rb_intern("max64KB")) prefs.frameInfo.blockSizeID = LZ4F_max64KB;
            else if (bs_id == rb_intern("max256KB")) prefs.frameInfo.blockSizeID = LZ4F_max256KB;
            else if (bs_id == rb_intern("max1MB")) prefs.frameInfo.blockSizeID = LZ4F_max1MB;
            else if (bs_id == rb_intern("max4MB")) prefs.frameInfo.blockSizeID = LZ4F_max4MB;
        }

        VALUE block_mode = rb_hash_aref(options, ID2SYM(rb_intern("block_mode")));
        if (!NIL_P(block_mode)) {
            ID bm_id = SYM2ID(block_mode);
            if (bm_id == rb_intern("linked")) prefs.frameInfo.blockMode = LZ4F_blockLinked;
            else if (bm_id == rb_intern("independent")) prefs.frameInfo.blockMode = LZ4F_blockIndependent;
        }

        VALUE checksum = rb_hash_aref(options, ID2SYM(rb_intern("checksum")));
        if (RTEST(checksum)) {
            prefs.frameInfo.contentChecksumFlag = LZ4F_contentChecksumEnabled;
        }

        VALUE comp_level = rb_hash_aref(options, ID2SYM(rb_intern("compression_level")));
        if (!NIL_P(comp_level)) {
            prefs.compressionLevel = NUM2INT(comp_level);
        }
    }

    size_t dst_capacity = LZ4F_compressFrameBound(src_size, &prefs);
    VALUE result = rb_str_buf_new(dst_capacity);
    char* dst = RSTRING_PTR(result);

    size_t compressed_size = LZ4F_compressFrame(dst, dst_capacity, src, src_size, &prefs);

    if (LZ4F_isError(compressed_size)) {
        rb_raise(eLZ4FrameError, "Frame compression failed: %s",
                 LZ4F_getErrorName(compressed_size));
    }

    rb_str_set_len(result, compressed_size);
    return result;
}

/*
 * call-seq:
 *   LZ4Frame.decompress_frame(source) -> decompressed_string
 *
 * Decompresses a complete LZ4 frame.
 */
static VALUE
lz4frame_decompress_frame_wrapper(VALUE self, VALUE source)
{
    Check_Type(source, T_STRING);

    const char* src = RSTRING_PTR(source);
    size_t src_size = RSTRING_LEN(source);

    /* Create decompression context */
    LZ4F_dctx* dctx;
    LZ4F_errorCode_t err = LZ4F_createDecompressionContext(&dctx, LZ4F_VERSION);
    if (LZ4F_isError(err)) {
        rb_raise(eLZ4FrameError, "Failed to create decompression context: %s",
                 LZ4F_getErrorName(err));
    }

    /* Allocate output buffer - start with 4x input size, may need to grow */
    size_t dst_capacity = src_size * 4;
    if (dst_capacity < 1024) dst_capacity = 1024;

    VALUE result = rb_str_buf_new(dst_capacity);
    char* dst = RSTRING_PTR(result);
    size_t total_decompressed = 0;

    size_t src_pos = 0;

    while (src_pos < src_size) {
        size_t src_remaining = src_size - src_pos;
        size_t dst_remaining = dst_capacity - total_decompressed;

        /* Ensure we have space, grow if needed */
        if (dst_remaining < 64 * 1024) {
            dst_capacity *= 2;
            rb_str_resize(result, dst_capacity);
            dst = RSTRING_PTR(result);
            dst_remaining = dst_capacity - total_decompressed;
        }

        size_t ret = LZ4F_decompress(dctx,
                                     dst + total_decompressed, &dst_remaining,
                                     src + src_pos, &src_remaining,
                                     NULL);

        if (LZ4F_isError(ret)) {
            LZ4F_freeDecompressionContext(dctx);
            rb_raise(eLZ4FrameError, "Frame decompression failed: %s",
                     LZ4F_getErrorName(ret));
        }

        src_pos += src_remaining;
        total_decompressed += dst_remaining;

        /* ret == 0 means frame is complete */
        if (ret == 0) {
            break;
        }
    }

    LZ4F_freeDecompressionContext(dctx);

    rb_str_set_len(result, total_decompressed);
    return result;
}

/*
 * call-seq:
 *   LZ4Frame.version -> integer
 *
 * Returns the LZ4F API version number.
 */
static VALUE
lz4frame_version_wrapper(VALUE self)
{
    return INT2NUM(LZ4F_getVersion());
}

/*
 * call-seq:
 *   LZ4Frame.compression_level_max -> integer
 *
 * Returns the maximum compression level supported.
 */
static VALUE
lz4frame_compression_level_max_wrapper(VALUE self)
{
    return INT2NUM(LZ4F_compressionLevel_max());
}

/*
 * Extension initialization
 */
void
Init_lz4_native(void)
{
    /* Main module */
    mLZ4Native = rb_define_module("LZ4Native");

    /* LZ4 basic module */
    mLZ4 = rb_define_module_under(mLZ4Native, "LZ4");
    rb_define_singleton_method(mLZ4, "compress_default", lz4_compress_default_wrapper, 1);
    rb_define_singleton_method(mLZ4, "decompress_safe", lz4_decompress_safe_wrapper, 2);
    rb_define_singleton_method(mLZ4, "compress_bound", lz4_compress_bound_wrapper, 1);
    rb_define_singleton_method(mLZ4, "compress_fast", lz4_compress_fast_wrapper, 2);
    rb_define_singleton_method(mLZ4, "version_number", lz4_version_number_wrapper, 0);
    rb_define_singleton_method(mLZ4, "version_string", lz4_version_string_wrapper, 0);

    /* LZ4HC module */
    mLZ4HC = rb_define_module_under(mLZ4Native, "LZ4HC");
    rb_define_singleton_method(mLZ4HC, "compress", lz4hc_compress_wrapper, -1);
    rb_define_singleton_method(mLZ4HC, "sizeof_state", lz4hc_sizeof_state_wrapper, 0);

    /* LZ4Frame module */
    mLZ4Frame = rb_define_module_under(mLZ4Native, "LZ4Frame");
    rb_define_singleton_method(mLZ4Frame, "compress_frame", lz4frame_compress_frame_wrapper, -1);
    rb_define_singleton_method(mLZ4Frame, "decompress_frame", lz4frame_decompress_frame_wrapper, 1);
    rb_define_singleton_method(mLZ4Frame, "version", lz4frame_version_wrapper, 0);
    rb_define_singleton_method(mLZ4Frame, "compression_level_max", lz4frame_compression_level_max_wrapper, 0);

    /* Exception classes */
    eLZ4Error = rb_define_class_under(mLZ4Native, "Error", rb_eStandardError);
    eLZ4CompressionError = rb_define_class_under(mLZ4Native, "CompressionError", eLZ4Error);
    eLZ4DecompressionError = rb_define_class_under(mLZ4Native, "DecompressionError", eLZ4Error);
    eLZ4FrameError = rb_define_class_under(mLZ4Native, "FrameError", eLZ4Error);

    /* Constants */
    rb_define_const(mLZ4, "MAX_INPUT_SIZE", INT2NUM(LZ4_MAX_INPUT_SIZE));
    rb_define_const(mLZ4HC, "CLEVEL_MIN", INT2NUM(LZ4HC_CLEVEL_MIN));
    rb_define_const(mLZ4HC, "CLEVEL_DEFAULT", INT2NUM(LZ4HC_CLEVEL_DEFAULT));
    rb_define_const(mLZ4HC, "CLEVEL_MAX", INT2NUM(LZ4HC_CLEVEL_MAX));
}
