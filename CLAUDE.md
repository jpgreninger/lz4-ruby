# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Project Overview

**lz4-native-ruby** is a comprehensive Ruby gem providing complete native bindings to the LZ4 compression library. It includes full support for all external interfaces from lz4.h, lz4hc.h, and lz4frame.h, with the LZ4 source code bundled directly into the gem.

Version: 1.0.1
Author: John Greninger (jgreninger@hotmail.com)
License: BSD-2-Clause (matching LZ4 library)

## Repository Structure

```
├── ext/lz4_native/          # C extension code
│   ├── lz4_native.c         # Main Ruby binding implementation
│   ├── extconf.rb           # Extension configuration and build script
│   ├── lz4.c/h              # LZ4 core library (bundled source)
│   ├── lz4hc.c/h            # LZ4 high-compression mode
│   ├── lz4frame.c/h         # LZ4 frame format support
│   └── xxhash.c/h           # XXHash dependency for frames
├── lib/
│   ├── lz4_native.rb        # High-level Ruby API
│   └── lz4_native/
│       └── version.rb       # Version constant
├── test/                    # Comprehensive test suite
│   ├── test_helper.rb
│   ├── test_lz4_basic.rb    # Basic compression/decompression tests
│   ├── test_lz4hc.rb        # High-compression mode tests
│   └── test_lz4frame.rb     # Frame format tests
└── lz4-native-ruby.gemspec  # Gem specification
```

## Architecture

### Three-Layer API Design

1. **High-Level API** (`LZ4Native` module in lib/lz4_native.rb):
   - Simple convenience methods: `compress()`, `decompress()`, `compress_hc()`, etc.
   - Ideal for most users
   - Handles common use cases with sensible defaults

2. **Mid-Level API** (C extension modules):
   - `LZ4Native::LZ4` - Block compression/decompression
   - `LZ4Native::LZ4HC` - High-compression variants
   - `LZ4Native::LZ4Frame` - Self-contained frame format
   - Direct mapping to LZ4 C API functions

3. **Native C Extension** (ext/lz4_native/lz4_native.c):
   - Implements Ruby bindings using Ruby C API
   - Manages memory allocation and type conversions
   - Provides error handling with custom exception classes
   - Bundles and compiles LZ4 source code directly

### Key Design Decisions

- **Bundled Source**: LZ4 C source files are included in ext/lz4_native/ and compiled as part of the extension, eliminating external dependencies
- **Safety First**: Uses `LZ4_decompress_safe()` rather than `LZ4_decompress_fast()` to protect against malicious data
- **Frame Format Support**: Complete implementation of LZ4 frame format for portable, self-contained compressed data
- **Error Handling**: Custom exception hierarchy (CompressionError, DecompressionError, FrameError) for precise error reporting

## Development Commands

### Building and Testing

```bash
# Install dependencies
bundle install

# Compile the C extension
bundle exec rake compile

# Run all tests (39 tests across 3 test files)
bundle exec rake test

# Run specific test file
bundle exec ruby test/test_lz4_basic.rb

# Clean build artifacts
rm -rf tmp/ lib/lz4_native/*.so lib/lz4_native/*.bundle

# Build gem package
bundle exec rake build

# Install gem locally for testing
gem install --user-install pkg/lz4-native-ruby-1.0.1.gem
```

### Testing Individual Components

```bash
# Test only basic LZ4 compression
bundle exec ruby -Ilib -Itest test/test_lz4_basic.rb

# Test only high-compression mode
bundle exec ruby -Ilib -Itest test/test_lz4hc.rb

# Test only frame format
bundle exec ruby -Ilib -Itest test/test_lz4frame.rb
```

## C Extension Development

### Building the Extension

The extension uses `mkmf` for configuration and compilation:

1. `extconf.rb` sets up include paths and compiler flags
2. Explicitly lists source files to compile: `lz4_native.c`, `lz4.c`, `lz4hc.c`, `lz4frame.c`, `xxhash.c`
3. Creates Makefile with optimizations (`-O3`) and warnings enabled

### Adding New Bindings

When adding new LZ4 API functions to the C extension (ext/lz4_native/lz4_native.c):

1. **Wrapper Function Pattern**:
   ```c
   static VALUE
   lz4_function_wrapper(VALUE self, VALUE arg)
   {
       Check_Type(arg, T_STRING);  // Validate Ruby argument types

       const char* src = RSTRING_PTR(arg);
       int src_size = (int)RSTRING_LEN(arg);

       // Allocate output buffer
       VALUE result = rb_str_buf_new(buffer_size);
       char* dst = RSTRING_PTR(result);

       // Call LZ4 C function
       int ret = LZ4_function(src, dst, src_size, dst_capacity);

       // Check for errors
       if (ret < 0) {
           rb_raise(eLZ4Error, "Function failed");
       }

       rb_str_set_len(result, ret);
       return result;
   }
   ```

2. **Register in Init_lz4_native()**:
   ```c
   rb_define_singleton_method(mLZ4, "function_name", lz4_function_wrapper, 1);
   ```

3. **Add Tests**: Create corresponding test cases in the appropriate test file

4. **Update Documentation**: Add usage examples to README.md and method documentation

### Memory Management

- Use `rb_str_buf_new()` for allocating string buffers
- Always call `rb_str_set_len()` after filling a buffer to set the correct length
- LZ4 library handles its own internal allocations
- No explicit cleanup needed for simple compress/decompress operations
- Streaming operations (not yet implemented) require create/free context pairs

## Testing Strategy

The gem follows Test-Driven Development (TDD) principles with comprehensive coverage:

- **test_lz4_basic.rb** (14 tests): Core compression/decompression, version info, bounds checking
- **test_lz4hc.rb** (10 tests): High-compression modes, level variations, compression ratio comparisons
- **test_lz4frame.rb** (15 tests): Frame compression/decompression, option handling, error cases

All tests run in ~0.02 seconds with 86 assertions.

### Test Coverage Includes

- Round-trip compression/decompression verification
- Multiple data sizes (small, medium, large)
- All compression levels (1-12 for HC)
- Frame format options (block sizes, checksums, block modes)
- Error conditions (corrupt data, insufficient buffers)
- High-level convenience API
- Constants and version information

## LZ4 API Coverage

### Implemented (Core Features)

**lz4.h (Block Compression)**:
- `LZ4_compress_default()` - Standard compression
- `LZ4_decompress_safe()` - Safe decompression
- `LZ4_compress_fast()` - Fast compression with acceleration
- `LZ4_compressBound()` - Calculate max compressed size
- `LZ4_versionNumber()`, `LZ4_versionString()` - Version info

**lz4hc.h (High Compression)**:
- `LZ4_compress_HC()` - High-compression mode with levels 1-12
- `LZ4_sizeofStateHC()` - State size information

**lz4frame.h (Frame Format)**:
- `LZ4F_compressFrame()` - Complete frame compression
- `LZ4F_decompress()` - Frame decompression
- `LZ4F_getVersion()` - Frame API version
- `LZ4F_compressionLevel_max()` - Max compression level
- Frame options: block sizes, block modes, checksums, compression levels

### Not Yet Implemented (Advanced Features)

These APIs are available in the bundled LZ4 source but not yet exposed through Ruby bindings:

**Streaming Compression** (lz4.h):
- `LZ4_createStream()`, `LZ4_freeStream()`
- `LZ4_loadDict()`, `LZ4_compress_fast_continue()`
- `LZ4_saveDict()`, `LZ4_setStreamDecode()`

**Advanced HC** (lz4hc.h):
- `LZ4_createStreamHC()`, `LZ4_freeStreamHC()`
- `LZ4_compress_HC_continue()`, `LZ4_compress_HC_destSize()`
- `LZ4_loadDictHC()`, `LZ4_saveDictHC()`

**Advanced Frame** (lz4frame.h):
- `LZ4F_createCompressionContext()`, `LZ4F_freeCompressionContext()`
- `LZ4F_compressBegin()`, `LZ4F_compressUpdate()`, `LZ4F_compressEnd()`
- `LZ4F_createDecompressionContext()`, streaming decompression
- Dictionary support, custom memory allocation

To implement these, follow the wrapper pattern in ext/lz4_native/lz4_native.c, manage context structs using Ruby's `Data_Wrap_Struct`, and ensure proper cleanup with `Data_Get_Struct` and finalizers.

## Common Development Tasks

### Updating LZ4 Source Code

To update to a newer version of LZ4:

1. Download new version from https://github.com/lz4/lz4
2. Replace files in ext/lz4_native/: `lz4.c/h`, `lz4hc.c/h`, `lz4frame.c/h`, `xxhash.c/h`
3. Run `bundle exec rake clean compile test` to verify compatibility
4. Check for new API functions in headers and consider adding bindings
5. Update version references in README.md

### Debugging C Extension

```bash
# Enable debug symbols
CFLAGS="-g -O0" bundle exec rake compile

# Use gdb with Ruby
gdb --args ruby test/test_lz4_basic.rb

# Common debugging checks
ruby -r./lib/lz4_native -e "puts LZ4Native::LZ4.version_string"
ruby -r./lib/lz4_native -e "p LZ4Native.compress('test').bytes"
```

### Performance Benchmarking

```ruby
require 'lz4_native'
require 'benchmark'

data = "x" * 1_000_000

Benchmark.bm do |x|
  x.report("compress:") { 100.times { LZ4Native.compress(data) } }
  x.report("compress_hc:") { 100.times { LZ4Native.compress_hc(data, 9) } }

  compressed = LZ4Native.compress(data)
  x.report("decompress:") { 100.times { LZ4Native.decompress(compressed, 2_000_000) } }
end
```

## gem install Configuration

The gemspec is configured for publishing to rubygems.org:

- Name: `lz4-native-ruby`
- Homepage: https://github.com/jgreninger/lz4-native-ruby (update this URL if repository is published)
- Files included: lib/, ext/, test/, documentation files
- Extensions: `ext/lz4_native/extconf.rb` triggers native compilation
- Dependencies: None for runtime; rake, minitest, rake-compiler for development

Users install via: `gem install lz4-native-ruby`

## Important Notes for Future Development

1. **Thread Safety**: Current implementation is thread-safe for basic operations. Streaming operations will need careful design with proper locking if added.

2. **Ruby GC Interaction**: String buffers are properly managed. If adding streaming with persistent state, use `Data_Wrap_Struct` with proper mark and free functions.

3. **Error Handling**: Always use safe decompression functions. Never expose `LZ4_decompress_fast()` as it's vulnerable to malicious data.

4. **Portability**: Build system uses mkmf which works across platforms. Test on Linux, macOS, and Windows.

5. **Versioning**: Gem version (1.0.1) is independent of bundled LZ4 version (currently 1.10.0). Document both clearly.

6. **Performance**: LZ4 is designed for speed (>500 MB/s compression, multiple GB/s decompression). Ruby overhead is minimal for reasonably sized buffers (>1KB).
