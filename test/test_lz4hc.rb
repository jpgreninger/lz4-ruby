require "test_helper"

class TestLZ4HC < Minitest::Test
  def setup
    @test_data = "Hello, World! " * 100
    @large_data = "The quick brown fox jumps over the lazy dog. " * 1000
  end

  def test_compress_default_level
    compressed = LZ4Native::LZ4HC.compress(@test_data)
    assert compressed.is_a?(String)
    assert compressed.bytesize < @test_data.bytesize
    assert compressed.bytesize > 0

    # Should be decompressible with standard LZ4
    decompressed = LZ4Native::LZ4.decompress_safe(compressed, @test_data.bytesize * 2)
    assert_equal @test_data, decompressed
  end

  def test_compress_specific_levels
    [1, 5, 9, 12].each do |level|
      compressed = LZ4Native::LZ4HC.compress(@test_data, level)
      assert compressed.is_a?(String)
      assert compressed.bytesize > 0

      decompressed = LZ4Native::LZ4.decompress_safe(compressed, @test_data.bytesize * 2)
      assert_equal @test_data, decompressed
    end
  end

  def test_higher_compression_levels_produce_smaller_output
    level_1 = LZ4Native::LZ4HC.compress(@large_data, 1)
    level_12 = LZ4Native::LZ4HC.compress(@large_data, 12)

    # Higher compression levels should generally produce smaller output
    # Though this isn't guaranteed for all data, it's true for repetitive data
    assert level_12.bytesize <= level_1.bytesize
  end

  def test_hc_vs_default_compression_ratio
    default_compressed = LZ4Native::LZ4.compress_default(@large_data)
    hc_compressed = LZ4Native::LZ4HC.compress(@large_data, 9)

    # HC should generally compress better than default
    assert hc_compressed.bytesize <= default_compressed.bytesize
  end

  def test_sizeof_state
    size = LZ4Native::LZ4HC.sizeof_state
    assert size.is_a?(Integer)
    assert size > 0
  end

  def test_high_level_compress_hc
    compressed = LZ4Native.compress_hc(@test_data)
    assert compressed.is_a?(String)
    decompressed = LZ4Native.decompress(compressed, @test_data.bytesize * 2)
    assert_equal @test_data, decompressed
  end

  def test_high_level_compress_hc_with_level
    compressed = LZ4Native.compress_hc(@test_data, 12)
    assert compressed.is_a?(String)
    decompressed = LZ4Native.decompress(compressed, @test_data.bytesize * 2)
    assert_equal @test_data, decompressed
  end

  def test_constants
    assert LZ4Native::LZ4HC::CLEVEL_MIN.is_a?(Integer)
    assert LZ4Native::LZ4HC::CLEVEL_DEFAULT.is_a?(Integer)
    assert LZ4Native::LZ4HC::CLEVEL_MAX.is_a?(Integer)
    assert LZ4Native::LZ4HC::CLEVEL_MIN < LZ4Native::LZ4HC::CLEVEL_DEFAULT
    assert LZ4Native::LZ4HC::CLEVEL_DEFAULT < LZ4Native::LZ4HC::CLEVEL_MAX
  end
end
