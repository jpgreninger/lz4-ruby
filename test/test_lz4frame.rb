require "test_helper"

class TestLZ4Frame < Minitest::Test
  def setup
    @test_data = "Hello, World! " * 100
    @large_data = "A" * 100000
  end

  def test_version
    version = LZ4Native::LZ4Frame.version
    assert version.is_a?(Integer)
    assert version > 0
  end

  def test_compression_level_max
    max_level = LZ4Native::LZ4Frame.compression_level_max
    assert max_level.is_a?(Integer)
    assert max_level >= 12
  end

  def test_compress_decompress_frame_default
    compressed = LZ4Native::LZ4Frame.compress_frame(@test_data)
    assert compressed.is_a?(String)
    assert compressed.bytesize > 0

    decompressed = LZ4Native::LZ4Frame.decompress_frame(compressed)
    assert_equal @test_data, decompressed
  end

  def test_compress_decompress_frame_large_data
    compressed = LZ4Native::LZ4Frame.compress_frame(@large_data)
    assert compressed.bytesize < @large_data.bytesize

    decompressed = LZ4Native::LZ4Frame.decompress_frame(compressed)
    assert_equal @large_data, decompressed
  end

  def test_frame_with_block_size_max64kb
    compressed = LZ4Native::LZ4Frame.compress_frame(@test_data, block_size: :max64KB)
    decompressed = LZ4Native::LZ4Frame.decompress_frame(compressed)
    assert_equal @test_data, decompressed
  end

  def test_frame_with_block_size_max256kb
    compressed = LZ4Native::LZ4Frame.compress_frame(@test_data, block_size: :max256KB)
    decompressed = LZ4Native::LZ4Frame.decompress_frame(compressed)
    assert_equal @test_data, decompressed
  end

  def test_frame_with_block_size_max1mb
    compressed = LZ4Native::LZ4Frame.compress_frame(@test_data, block_size: :max1MB)
    decompressed = LZ4Native::LZ4Frame.decompress_frame(compressed)
    assert_equal @test_data, decompressed
  end

  def test_frame_with_block_size_max4mb
    compressed = LZ4Native::LZ4Frame.compress_frame(@test_data, block_size: :max4MB)
    decompressed = LZ4Native::LZ4Frame.decompress_frame(compressed)
    assert_equal @test_data, decompressed
  end

  def test_frame_with_block_mode_linked
    compressed = LZ4Native::LZ4Frame.compress_frame(@test_data, block_mode: :linked)
    decompressed = LZ4Native::LZ4Frame.decompress_frame(compressed)
    assert_equal @test_data, decompressed
  end

  def test_frame_with_block_mode_independent
    compressed = LZ4Native::LZ4Frame.compress_frame(@test_data, block_mode: :independent)
    decompressed = LZ4Native::LZ4Frame.decompress_frame(compressed)
    assert_equal @test_data, decompressed
  end

  def test_frame_with_checksum
    compressed = LZ4Native::LZ4Frame.compress_frame(@test_data, checksum: true)
    decompressed = LZ4Native::LZ4Frame.decompress_frame(compressed)
    assert_equal @test_data, decompressed
  end

  def test_frame_with_compression_levels
    [0, 1, 5, 9, 12].each do |level|
      compressed = LZ4Native::LZ4Frame.compress_frame(@test_data, compression_level: level)
      decompressed = LZ4Native::LZ4Frame.decompress_frame(compressed)
      assert_equal @test_data, decompressed
    end
  end

  def test_frame_with_multiple_options
    options = {
      block_size: :max256KB,
      block_mode: :independent,
      checksum: true,
      compression_level: 9
    }
    compressed = LZ4Native::LZ4Frame.compress_frame(@test_data, options)
    decompressed = LZ4Native::LZ4Frame.decompress_frame(compressed)
    assert_equal @test_data, decompressed
  end

  def test_high_level_compress_frame
    compressed = LZ4Native.compress_frame(@test_data)
    assert compressed.is_a?(String)
  end

  def test_high_level_decompress_frame
    compressed = LZ4Native.compress_frame(@test_data)
    decompressed = LZ4Native.decompress_frame(compressed)
    assert_equal @test_data, decompressed
  end

  def test_high_level_compress_frame_with_options
    compressed = LZ4Native.compress_frame(@test_data, checksum: true, compression_level: 9)
    decompressed = LZ4Native.decompress_frame(compressed)
    assert_equal @test_data, decompressed
  end

  def test_decompress_corrupt_frame
    corrupt_data = "this is not a valid lz4 frame"
    assert_raises(LZ4Native::FrameError) do
      LZ4Native::LZ4Frame.decompress_frame(corrupt_data)
    end
  end

  def test_empty_data
    compressed = LZ4Native::LZ4Frame.compress_frame("")
    decompressed = LZ4Native::LZ4Frame.decompress_frame(compressed)
    assert_equal "", decompressed
  end
end
