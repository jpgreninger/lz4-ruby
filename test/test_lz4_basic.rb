require "test_helper"

class TestLZ4Basic < Minitest::Test
  def setup
    @test_data = "Hello, World! " * 100
    @small_data = "test"
    @large_data = "A" * 100000
  end

  def test_version_number
    version = LZ4Native::LZ4.version_number
    assert version.is_a?(Integer)
    assert version > 0
  end

  def test_version_string
    version = LZ4Native::LZ4.version_string
    assert version.is_a?(String)
    assert version.length > 0
  end

  def test_compress_bound
    bound = LZ4Native::LZ4.compress_bound(1000)
    assert bound.is_a?(Integer)
    assert bound > 1000
  end

  def test_compress_decompress_default
    compressed = LZ4Native::LZ4.compress_default(@test_data)
    assert compressed.is_a?(String)
    assert compressed.bytesize < @test_data.bytesize
    assert compressed.bytesize > 0

    decompressed = LZ4Native::LZ4.decompress_safe(compressed, @test_data.bytesize * 2)
    assert_equal @test_data, decompressed
  end

  def test_compress_decompress_small_data
    compressed = LZ4Native::LZ4.compress_default(@small_data)
    decompressed = LZ4Native::LZ4.decompress_safe(compressed, @small_data.bytesize * 2)
    assert_equal @small_data, decompressed
  end

  def test_compress_decompress_large_data
    compressed = LZ4Native::LZ4.compress_default(@large_data)
    assert compressed.bytesize < @large_data.bytesize

    decompressed = LZ4Native::LZ4.decompress_safe(compressed, @large_data.bytesize * 2)
    assert_equal @large_data, decompressed
  end

  def test_compress_fast
    accelerations = [1, 5, 10]
    accelerations.each do |accel|
      compressed = LZ4Native::LZ4.compress_fast(@test_data, accel)
      assert compressed.is_a?(String)
      assert compressed.bytesize > 0

      decompressed = LZ4Native::LZ4.decompress_safe(compressed, @test_data.bytesize * 2)
      assert_equal @test_data, decompressed
    end
  end

  def test_decompress_with_exact_size
    compressed = LZ4Native::LZ4.compress_default(@test_data)
    decompressed = LZ4Native::LZ4.decompress_safe(compressed, @test_data.bytesize)
    assert_equal @test_data, decompressed
  end

  def test_decompress_with_insufficient_size
    compressed = LZ4Native::LZ4.compress_default(@test_data)
    assert_raises(LZ4Native::DecompressionError) do
      LZ4Native::LZ4.decompress_safe(compressed, 10)
    end
  end

  def test_decompress_corrupt_data
    corrupt_data = "this is not compressed data"
    assert_raises(LZ4Native::DecompressionError) do
      LZ4Native::LZ4.decompress_safe(corrupt_data, 1000)
    end
  end

  def test_high_level_compress
    compressed = LZ4Native.compress(@test_data)
    assert compressed.is_a?(String)
    assert compressed.bytesize > 0
  end

  def test_high_level_decompress
    compressed = LZ4Native.compress(@test_data)
    decompressed = LZ4Native.decompress(compressed, @test_data.bytesize * 2)
    assert_equal @test_data, decompressed
  end

  def test_constants
    assert LZ4Native::LZ4::MAX_INPUT_SIZE.is_a?(Integer)
    assert LZ4Native::LZ4::MAX_INPUT_SIZE > 0
  end
end
