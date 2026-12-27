# Changelog

All notable changes to this project will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

The valid change types are:

- `Added` for new features.
- `Changed` for changes in existing functionality.
- `Deprecated` for soon-to-be removed features.
- `Removed` for now removed features.
- `Fixed` for any bug fixes.
- `Security` in case of vulnerabilities.

This should only be updated for the `release` branch.

## [2.0.0] - [TODO](#)

### Added

- `vpkparser`: `getFileMetadata` made public. Provides the archive index, data offset and byte count, along with the
  preload data

### CHANGED

- **(BREAKING)** `vpkparser`: Updated `Vpk` class to no longer take a copy of each file's preload data. The `span`
  passed to its
  constructor **must** outlive the `Vpk` and any references to its `File`s

### Removed

- **(BREAKING)** `vpkparser`: `readFile` as this forced unnecessary copies of file data
- **(BREAKING)** `vpkparser`: `getPreloadData` replaced with `getFileMetadata`

## [1.0.0] - [No PR](#)

### Added

- Initial (versioned) release
