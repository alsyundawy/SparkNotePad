cask "sparknotepad" do
  arch arm: "arm64", intel: "x86_64"

  version "1.6.5"
  # SHA256 checksums must be populated after v1.6.5 DMG release artifacts are published.
  sha256 arm:   :no_check,
         intel: :no_check

  url "https://github.com/alsyundawy/SparkNotePad/releases/download/v#{version}/SparkNotePad-v#{version}-#{arch}.dmg",
      verified: "github.com/alsyundawy/SparkNotePad/"
  name "SparkNotePad"
  desc "Lightweight and high-performance native text and source code editor"
  homepage "https://github.com/alsyundawy/SparkNotePad"

  livecheck do
    url :url
    strategy :github_latest
  end

  auto_updates true
  depends_on macos: ">= :monterey"

  app "SparkNotePad.app"
  binary "#{appdir}/SparkNotePad.app/Contents/MacOS/SparkNotePad", target: "sparknotepad"

  zap trash: [
    "~/Library/Application Support/SparkNotePad",
    "~/Library/Caches/io.github.alsyundawy.SparkNotePad",
    "~/Library/Preferences/SparkNotePad",
    "~/Library/Preferences/io.github.alsyundawy.SparkNotePad.plist",
    "~/Library/Saved Application State/io.github.alsyundawy.SparkNotePad.savedState",
  ]
end
