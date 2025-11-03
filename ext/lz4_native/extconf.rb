require 'mkmf'

# Set extension name
extension_name = 'lz4_native/lz4_native'

# Add the current directory to include path for lz4 headers
$INCFLAGS << " -I$(srcdir)"

# Compiler flags for optimization and warnings
$CFLAGS << " -O3 -Wall -Wno-unused-function"

# Check for required headers (they should be in the same directory)
unless have_header('lz4.h')
  abort "lz4.h not found. Please ensure LZ4 source files are present."
end

unless have_header('lz4hc.h')
  abort "lz4hc.h not found. Please ensure LZ4 source files are present."
end

unless have_header('lz4frame.h')
  abort "lz4frame.h not found. Please ensure LZ4 source files are present."
end

# Specify the source files explicitly
# This is better than relying on automatic detection
$srcs = ['lz4_native.c', 'lz4.c', 'lz4hc.c', 'lz4frame.c', 'xxhash.c']
$objs = $srcs.map { |s| s.sub('.c', '.o') }

# Create Makefile
create_makefile(extension_name)

puts "Extension configuration complete. LZ4 source files will be compiled and linked."
