#ifndef WINDOWS_COMPAT_H
#define WINDOWS_COMPAT_H

#ifdef _WIN32

#include <glib.h>
#include <string.h>
#include <ctype.h>
#include <sys/stat.h>
#include <windows.h>
#include <io.h>
#include <dirent.h>

// Define off_t for Windows
#ifndef _OFF_T_DEFINED
#define _OFF_T_DEFINED
typedef gint64 off_t;
#endif

// Constants for flock (Windows doesn't have flock, we'll use file locking mechanisms)
#define LOCK_SH 1   // Shared lock
#define LOCK_EX 2   // Exclusive lock
#define LOCK_NB 4   // Non-blocking
#define LOCK_UN 8   // Unlock

// Constants for fstatat
#define AT_SYMLINK_NOFOLLOW 0x100

// fnmatch implementation for Windows
#define FNM_NOMATCH 1
#define FNM_NOESCAPE 0x01
#define FNM_PATHNAME 0x02
#define FNM_PERIOD 0x04
#define FNM_LEADING_DIR 0x08
#define FNM_CASEFOLD 0x10

static int fnmatch(const char *pattern, const char *string, int flags)
{
    GPatternSpec *pspec = g_pattern_spec_new(pattern);
    gboolean result = g_pattern_spec_match_string(pspec, string);
    g_pattern_spec_free(pspec);
    return result ? 0 : FNM_NOMATCH;
}

// strverscmp implementation for Windows
static int strverscmp(const char *s1, const char *s2)
{
    while (*s1 && *s2) {
        if (isdigit(*s1) && isdigit(*s2)) {
            // Compare numbers
            char *end1, *end2;
            long num1 = strtol(s1, &end1, 10);
            long num2 = strtol(s2, &end2, 10);

            if (num1 != num2) {
                return (num1 < num2) ? -1 : 1;
            }

            s1 = end1;
            s2 = end2;
        } else {
            if (*s1 != *s2) {
                return (unsigned char)*s1 - (unsigned char)*s2;
            }
            s1++;
            s2++;
        }
    }

    return (unsigned char)*s1 - (unsigned char)*s2;
}

// flock implementation for Windows (simplified)
static int flock(int fd, int operation)
{
    // Windows file locking is different, for now return success
    // A proper implementation would use Windows file locking APIs
    return 0;
}

// dirfd implementation for Windows (not available on Windows)
static int dirfd(DIR *dirp)
{
    // Windows doesn't have dirfd, return -1 to indicate error
    return -1;
}

// fstatat implementation for Windows (simplified)
static int fstatat(int dirfd, const char *pathname, struct stat *statbuf, int flags)
{
    // For simplicity, just use stat on Windows
    // A proper implementation would handle the dirfd and flags
    return stat(pathname, statbuf);
}

// lstat implementation for Windows (use stat since Windows doesn't have symlinks in the same way)
static int lstat(const char *pathname, struct stat *statbuf)
{
    return stat(pathname, statbuf);
}

// strcasestr implementation for Windows (case-insensitive string search)
static char *strcasestr(const char *haystack, const char *needle)
{
    if (!*needle) {
        return (char *)haystack;
    }

    while (*haystack) {
        const char *h = haystack;
        const char *n = needle;

        while (*h && *n && tolower(*h) == tolower(*n)) {
            h++;
            n++;
        }

        if (!*n) {
            return (char *)haystack;
        }

        haystack++;
    }

    return NULL;
}

// Desktop application info stubs for Windows
typedef void GDesktopAppInfo;

// Define autoptr cleanup function for GDesktopAppInfo
static inline void g_desktop_app_info_free(GDesktopAppInfo *info) {
    // No-op for stub implementation
}

G_DEFINE_AUTOPTR_CLEANUP_FUNC(GDesktopAppInfo, g_desktop_app_info_free)

static GDesktopAppInfo *g_desktop_app_info_new_from_filename(const char *filename)
{
    return NULL; // Not implemented on Windows
}

static GDesktopAppInfo *g_desktop_app_info_new(const char *app_id)
{
    return NULL; // Not implemented on Windows
}

// strptime implementation for Windows (simplified version)
static char *strptime(const char *s, const char *format, struct tm *tm)
{
    // This is a very basic implementation of strptime for Windows
    // In a real implementation, you'd want to handle more format codes

    // For now, just return NULL to indicate parsing failure
    // FSearch can still work without some advanced date parsing features
    return NULL;
}

// Convert Windows local encoding to UTF-8 for proper display
static char *convert_to_utf8(const char *input) {
    if (!input) {
        return NULL;
    }

    // Check if the string is already valid UTF-8
    if (g_utf8_validate(input, -1, NULL)) {
        return strdup(input);
    }

    // Try to convert from local encoding (usually CP936/GBK on Chinese Windows)
    const char *charset = NULL;

    // Get current locale charset
    g_autoptr(GString) local_encoding = g_string_new("");
    if (getenv("LC_CTYPE")) {
        g_string_append(local_encoding, getenv("LC_CTYPE"));
    } else if (getenv("LC_ALL")) {
        g_string_append(local_encoding, getenv("LC_ALL"));
    } else if (getenv("LANG")) {
        g_string_append(local_encoding, getenv("LANG"));
    } else {
        g_string_append(local_encoding, "CP936"); // Default to GBK for Chinese Windows
    }

    // Extract charset from locale (e.g., "zh_CN.UTF-8" -> "UTF-8")
    char *dot = strchr(local_encoding->str, '.');
    if (dot) {
        charset = dot + 1;
    } else {
        charset = "CP936"; // Default GBK
    }

    // Try to convert
    gsize bytes_read, bytes_written;
    char *result = g_convert(input, -1, "UTF-8", charset, &bytes_read, &bytes_written, NULL);

    if (result) {
        return result;
    }

    // Fallback: try common Chinese encodings
    const char *fallback_encodings[] = {"CP936", "GBK", "GB18030", "BIG5", NULL};
    for (int i = 0; fallback_encodings[i]; i++) {
        result = g_convert(input, -1, "UTF-8", fallback_encodings[i], &bytes_read, &bytes_written, NULL);
        if (result) {
            return result;
        }
    }

    // Last resort: return a cleaned up version (replace invalid bytes)
    return g_str_to_ascii(input, "UTF-8");
}

#endif // _WIN32

#endif // WINDOWS_COMPAT_H