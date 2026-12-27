#pragma once

#include <filesystem>
#include <optional>
#include <set>
#include <source-parsers-shared/internal/case-insensitive-map.hpp>
#include <span>

namespace VpkParser {
  struct DirectoryContents {
    /**
     * Subdirectories of the listed directory.
     */
    std::set<std::filesystem::path> directories;

    /**
     * Files in the listed directory.
     */
    std::set<std::filesystem::path> files;
  };

  struct File {
    uint16_t archiveIndex;
    uint32_t offset;
    uint32_t size;

    /**
     * Preload data from the VPK index.
     * Must be prepended to the data loaded from the archive containing this file.
     */
    std::span<const std::byte> preloadData;
  };

  class Vpk {
  public:
    Vpk() = default;

    explicit Vpk(const std::span<const std::byte>& data);

    [[nodiscard]] const File& getFileMetadata(const std::filesystem::path& path) const;

    /**
     * Lists the subdirectories and files of the given directory.
     * @param path Path to list.
     * @return Subdirectories and files
     */
    [[nodiscard]] DirectoryContents list(const std::filesystem::path& path) const;

    [[nodiscard]] bool fileExists(const std::filesystem::path& path) const;

  private:
    struct PathComponents {
      std::string extension;
      std::string directory;
      std::string filename;
    };

    /**
     * By extension, then directory, then filename.
     */
    SourceParsers::Internal::CaseInsensitiveMap<
      SourceParsers::Internal::CaseInsensitiveMap<SourceParsers::Internal::CaseInsensitiveMap<File>>
    >
      files;

    [[nodiscard]] static PathComponents splitPath(const std::filesystem::path& path);

    [[nodiscard]] static std::string getVpkDirectory(const std::filesystem::path& path);

    [[nodiscard]] static std::optional<std::string> getSubdirectory(
      const std::string& parentDirectory, const std::string& childDirectory
    );
  };
}
