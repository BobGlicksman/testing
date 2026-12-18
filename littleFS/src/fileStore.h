/*
 * fileStore.h
 *
 * Small, reusable helpers for storing and loading string data in files on the
 * Device OS LittleFS flash file system (Photon 2, P2, and Gen 3 devices).
 *
 * These helpers wrap the POSIX file API exposed by Device OS. They have no
 * application-specific dependencies, so this .h/.cpp pair can be copied into
 * another Particle project as-is.
 *
 * Typical path: files live under "/usr", which Device OS creates on the
 * LittleFS volume (e.g. "/usr/data.txt").
 */

#pragma once

#include "Particle.h"

namespace fileStore {

// Write data to path, creating the file or truncating it if it already exists.
// Returns true on success.
bool write(const char* path, const String& data);

// Read the entire contents of path into data, up to maxLen bytes. On success
// data holds the file contents and the function returns true. If the file is
// larger than maxLen, or on any read error, data is emptied and the function
// returns false. maxLen bounds the RAM used, so pass a value that fits your
// device and use case; the default suits small config/cloud payloads.
bool read(const char* path, String& data, size_t maxLen = 1024);

// Append data to path, creating the file if needed. Returns true on success.
bool append(const char* path, const String& data);

// Returns true if path exists and is a regular file.
bool exists(const char* path);

// Delete path. Returns true on success (a missing file is reported as false).
bool remove(const char* path);

// Returns the size of path in bytes, or -1 if it does not exist.
int size(const char* path);

} // namespace fileStore
