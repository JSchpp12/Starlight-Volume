# starlight-volume

Volume library for Starlight (`star::volume`): VDB/NanoVDB loading for GPU consumption and the volume library service.

## Layout

- `io/` — discovery and resolution of the VDB library: root scan (`VDBLibraryReader`), per-folder source resolution (`VDBLibraryEntryReader`), source decompression (`VolumeFile`, `VolumeDirectoryProcessor`).
- `service/` — `VDBFileService`, which owns the library scan, resolves entries asynchronously, and answers `GetVDBRegistration` lookups (`AllVDBs`, `ByHandle`, `ByDisplayName`, `ByVolumePath`).
- `data/` — `VolumeDataBase` and grid-class-specific processors (`FogData`, `LevelSetData`); loads OpenVDB grids and converts them to NanoVDB.
- `transfer/` — `VDBTransfer`, which stages volume data for GPU upload.
- `material/` — `VolumeDataMaterial`, the StarMaterial owning the volume compute pipeline's volume-input set (pipeline set 1, including the swappable VDB buffer).
- `command/` — lookup command, reply view (`VDBQueryResult`), and registration types.

## Build

Requires C++23 and CMake 3.26+. Dependencies: `starlight_common`, Starlight (`Starlight::starlight`), OpenVDB, TBB, zstd. Exports the target `Starlight::volume`.

```cmake
add_subdirectory(extern/starlight-volume)
target_link_libraries(app PRIVATE Starlight::volume)
```

To build unit tests, configure with `-DSTARLIGHT_VOLUME_BUILD_TESTS=ON` (requires GTest).
