/*
 * fileStore.cpp
 *
 * Implementation of the LittleFS helpers declared in fileStore.h. Uses the
 * POSIX file API provided by Device OS (open/read/write/close/fsync/unlink),
 * which operates on the LittleFS flash file system.
 */

#include "fileStore.h"

#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
#include <errno.h>

namespace fileStore {

bool write(const char* path, const String& data) {
    int fd = ::open(path, O_WRONLY | O_CREAT | O_TRUNC);
    if (fd < 0) {
        Log.error("fileStore: open %s failed, errno=%d", path, errno);
        return false;
    }

    const char* buf = data.c_str();
    size_t remaining = data.length();
    while (remaining > 0) {
        int written = ::write(fd, buf, remaining);
        if (written <= 0) {
            Log.error("fileStore: write %s failed, errno=%d", path, errno);
            ::close(fd);
            return false;
        }
        buf += written;
        remaining -= written;
    }

    ::fsync(fd);
    ::close(fd);
    return true;
}

bool append(const char* path, const String& data) {
    int fd = ::open(path, O_WRONLY | O_CREAT | O_APPEND);
    if (fd < 0) {
        Log.error("fileStore: open %s failed, errno=%d", path, errno);
        return false;
    }

    const char* buf = data.c_str();
    size_t remaining = data.length();
    while (remaining > 0) {
        int written = ::write(fd, buf, remaining);
        if (written <= 0) {
            Log.error("fileStore: append %s failed, errno=%d", path, errno);
            ::close(fd);
            return false;
        }
        buf += written;
        remaining -= written;
    }

    ::fsync(fd);
    ::close(fd);
    return true;
}

bool read(const char* path, String& data, size_t maxLen) {
    data = "";

    int fd = ::open(path, O_RDONLY);
    if (fd < 0) {
        Log.error("fileStore: open %s failed, errno=%d", path, errno);
        return false;
    }

    char buf[256];
    int n;
    bool ok = true;
    while ((n = ::read(fd, buf, sizeof(buf))) > 0) {
        if (data.length() + (unsigned)n > maxLen) {
            Log.error("fileStore: %s exceeds max size of %u bytes", path, maxLen);
            ok = false;
            break;
        }
        data.concat(buf, n);
    }

    if (n < 0) {
        Log.error("fileStore: read %s failed, errno=%d", path, errno);
        ok = false;
    }

    ::close(fd);

    if (!ok) {
        data = "";
    }
    return ok;
}

bool exists(const char* path) {
    struct stat st;
    if (::stat(path, &st) != 0) {
        return false;
    }
    return (st.st_mode & S_IFREG) != 0;
}

bool remove(const char* path) {
    if (::unlink(path) != 0) {
        Log.error("fileStore: unlink %s failed, errno=%d", path, errno);
        return false;
    }
    return true;
}

int size(const char* path) {
    struct stat st;
    if (::stat(path, &st) != 0) {
        return -1;
    }
    return (int)st.st_size;
}

} // namespace fileStore
