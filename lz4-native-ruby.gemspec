Gem::Specification.new do |spec|
  spec.name          = "lz4-native-ruby"
  spec.version       = "1.0.1"
  spec.authors       = ["John Greninger"]
  spec.email         = ["jgreninger@hotmail.com"]

  spec.summary       = %q{Native LZ4 compression bindings for Ruby}
  spec.description   = %q{Complete Ruby bindings for LZ4 compression library, including lz4.h, lz4hc.h, and lz4frame.h interfaces. Bundles the official LZ4 source code.}
  spec.homepage      = "https://github.com/jgreninger/lz4-native-ruby"
  spec.license       = "BSD-2-Clause"
  spec.required_ruby_version = Gem::Requirement.new(">= 2.5.0")

  spec.metadata["homepage_uri"] = spec.homepage
  spec.metadata["source_code_uri"] = spec.homepage
  spec.metadata["changelog_uri"] = "#{spec.homepage}/blob/master/CHANGELOG.md"

  # Specify which files should be added to the gem when it is released.
  spec.files = Dir.glob([
    "lib/**/*",
    "ext/**/*",
    "test/**/*",
    "*.md",
    "*.txt",
    "LICENSE"
  ], File::FNM_DOTMATCH).reject { |f| File.directory?(f) }

  spec.bindir        = "exe"
  spec.executables   = spec.files.grep(%r{^exe/}) { |f| File.basename(f) }
  spec.require_paths = ["lib"]
  spec.extensions    = ["ext/lz4_native/extconf.rb"]

  spec.add_development_dependency "rake", "~> 13.0"
  spec.add_development_dependency "minitest", "~> 5.0"
  spec.add_development_dependency "rake-compiler", "~> 1.0"
end
