# littleFS

A simple Particle firmware project that demonstrates using the LittleFS flash
file system on a **Photon 2**. It exposes two cloud functions to write and read
a file, and a cloud variable that holds the data after it is retrieved.

The file operations live in a small, reusable `fileStore` helper
(`src/fileStore.h` / `src/fileStore.cpp`) so the same code can be dropped into
another project.

## What it does

- `putData(data)` — cloud function that writes the passed string to
  `/usr/data.txt` and returns the number of bytes written (or `-1` on error).
- `getData()` — cloud function that reads `/usr/data.txt` back into the
  `retrievedData` buffer and returns the number of bytes read (or `-1` on error).
- `data` — cloud variable that exposes the most recently retrieved file contents.

## Hardware

- [Particle Photon 2](https://docs.particle.io/reference/datasheets/wi-fi/photon-2-datasheet/)
  (the file system is available on P2, Photon 2, and Gen 3 devices).

## Project layout

```
src/
  littleFS.ino     Application: setup()/loop(), cloud functions, cloud variable
  fileStore.h      Reusable LittleFS helper declarations
  fileStore.cpp    Reusable LittleFS helper implementation
project.properties Project metadata
```

The `fileStore` helper wraps the POSIX file API provided by Device OS
(`open`, `read`, `write`, `close`, `fsync`, `unlink`, `stat`) and offers:

```cpp
namespace fileStore {
bool write(const char* path, const String& data);            // create/truncate then write
bool append(const char* path, const String& data);           // append, creating if needed
bool read(const char* path, String& data, size_t maxLen = 1024); // read up to maxLen bytes
bool exists(const char* path);                               // true if a regular file
bool remove(const char* path);                               // delete the file
int  size(const char* path);                                 // size in bytes, or -1
}
```

## Using it from the Particle CLI

```
# Store data in the file
particle call <device-name> putData "hello littleFS"

# Read it back into the cloud variable
particle call <device-name> getData

# Read the cloud variable
particle get <device-name> data
```

## Building and flashing

Compile in the cloud from the project root:

```
particle compile p2 . --saveTo firmware.bin
```

Flash the device and watch the logs:

```
particle flash <device-name>
particle serial monitor --follow
```

## Reusing `fileStore` in another project

Copy `src/fileStore.h` and `src/fileStore.cpp` into the other project's `src/`
directory. The helper depends only on `Particle.h`, so no additional libraries
are required. Files are stored under `/usr`, a directory Device OS creates on
the LittleFS volume; pass any absolute path (for example `/usr/config.txt`) to
the helpers.

## Notes about LittleFS

- The file system is based on the open-source
  [LittleFS](https://github.com/littlefs-project/littlefs) project and uses the
  QSPI flash on the module (2 MB on the Photon 2).
- It is power-loss resilient and wear-leveled.
- Device OS uses part of the volume for its own data (DCT, emulated EEPROM,
  configuration), so not all of the 2 MB is available to applications.
- See the application note
  [File system](https://docs.particle.io/reference/device-os/file-system/) and
  the [File system API](https://docs.particle.io/reference/device-os/api/file-system/file-system/)
  for details.

## Support and Feedback

For support or feedback on Particle devices or Device OS, join the
[community](https://community.particle.io).
