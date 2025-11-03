require "lz4_native/version"
require "lz4_native/lz4_native" # C extension

module LZ4Native
  class Error < StandardError; end
  class CompressionError < Error; end
  class DecompressionError < Error; end
  class FrameError < Error; end

  # Simple block compression using default LZ4
  # @param data [String] Data to compress
  # @return [String] Compressed data
  def self.compress(data)
    LZ4.compress_default(data)
  end

  # Simple block decompression
  # @param data [String] Compressed data
  # @param max_size [Integer] Maximum expected decompressed size
  # @return [String] Decompressed data
  def self.decompress(data, max_size)
    LZ4.decompress_safe(data, max_size)
  end

  # High compression mode
  # @param data [String] Data to compress
  # @param level [Integer] Compression level (1-12, default 9)
  # @return [String] Compressed data
  def self.compress_hc(data, level = 9)
    LZ4HC.compress(data, level)
  end

  # Frame compression (self-contained format)
  # @param data [String] Data to compress
  # @param options [Hash] Frame compression options
  # @return [String] Compressed frame
  def self.compress_frame(data, options = {})
    LZ4Frame.compress_frame(data, options)
  end

  # Frame decompression
  # @param data [String] Compressed frame data
  # @return [String] Decompressed data
  def self.decompress_frame(data)
    LZ4Frame.decompress_frame(data)
  end
end
