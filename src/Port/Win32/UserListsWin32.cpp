// Windows implementation of the small INI/list helpers used by Loadorder.ini / Archives.ini / Modlist.ini.
// Full mod-folder overlay (SetModList/IsModLayerFile read VFS) is still POSIX-only; this file only provides
// the cross-platform list-file reads so Windows can honor Loadorder.ini/Archives.ini without the POSIX layer.
#ifdef _WIN32

#include "Port/Platform.h"
#include "Port/PortLog.h"

#include <windows.h>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

namespace
{
    static std::string g_kUserDir;

    static void Trim(std::string& s)
    {
        size_t a = 0;
        while (a < s.size() && (s[a] == ' ' || s[a] == '\t' || s[a] == '\r' || s[a] == '\n'))
            a++;
        size_t b = s.size();
        while (b > a && (s[b - 1] == ' ' || s[b - 1] == '\t' || s[b - 1] == '\r' || s[b - 1] == '\n'))
            b--;
        s = s.substr(a, b - a);
    }

    static bool KeyMatch(const char* a, const char* b)
    {
        if (!a || !b)
            return false;
        while (*a && *b)
        {
            char ca = *a++;
            char cb = *b++;
            if (ca >= 'A' && ca <= 'Z')
                ca = (char)(ca - 'A' + 'a');
            if (cb >= 'A' && cb <= 'Z')
                cb = (char)(cb - 'A' + 'a');
            if (ca != cb)
                return false;
        }
        return *a == 0 && *b == 0;
    }

    static std::string DirOf(const std::string& p)
    {
        size_t s = p.find_last_of("\\/");
        return s == std::string::npos ? std::string(".\\") : p.substr(0, s + 1);
    }

    static std::vector<std::string> ReadSectionLines(const char* apPath, const char* apSection)
    {
        std::vector<std::string> out;
        if (!apPath || !*apPath || !apSection || !*apSection)
            return out;
        HANDLE h = CreateFileA(apPath, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_EXISTING,
                               FILE_ATTRIBUTE_NORMAL, NULL);
        if (h == INVALID_HANDLE_VALUE)
            return out;
        DWORD size = GetFileSize(h, NULL);
        if (size == INVALID_FILE_SIZE || size == 0)
        {
            CloseHandle(h);
            return out;
        }
        std::string buf;
        buf.resize(size);
        DWORD read = 0;
        if (!ReadFile(h, &buf[0], size, &read, NULL))
        {
            CloseHandle(h);
            return out;
        }
        CloseHandle(h);
        buf.resize(read);

        bool inSection = false;
        size_t i = 0;
        while (i < buf.size())
        {
            size_t e = i;
            while (e < buf.size() && buf[e] != '\n' && buf[e] != '\r')
                e++;
            std::string line = buf.substr(i, e - i);
            i = e;
            while (i < buf.size() && (buf[i] == '\n' || buf[i] == '\r'))
                i++;
            Trim(line);
            if (line.empty() || line[0] == ';' || line[0] == '#')
                continue;
            if (line.front() == '[' && line.back() == ']')
            {
                std::string sec = line.substr(1, line.size() - 2);
                Trim(sec);
                inSection = KeyMatch(sec.c_str(), apSection);
                continue;
            }
            if (inSection)
                out.push_back(line);
        }
        return out;
    }

    static UInt32 CopyList(const std::vector<std::string>& items, char* out, UInt32 outSize)
    {
        if (!out || outSize < 2)
            return 0;
        UInt32 pos = 0;
        for (size_t i = 0; i < items.size(); i++)
        {
            const std::string& s = items[i];
            UInt32 need = (UInt32)s.size() + 1;
            if (pos + need + 1 > outSize)
                break;
            memcpy(out + pos, s.c_str(), need);
            pos += need;
        }
        out[pos++] = 0;
        if (pos == 1)
            out[1] = 0;
        return pos;
    }
}  // namespace

namespace port
{
    void SetModList(const char* apIniPath)
    {
    // Full mod overlay is not implemented on Windows yet. Keep INI dir for UserFilePath/ReadUserList.
        g_kUserDir = DirOf(apIniPath && *apIniPath ? apIniPath : "Oblivion.ini");
        PortLog(
            "mods: Windows mod-folder overlay not implemented; Loadorder.ini/Archives.ini list files are supported\n");
    }

    bool UserFilePath(const char* apName, char* acPath, UInt32 auiSize)
    {
        if (!apName || !*apName || !acPath || auiSize < 2)
            return false;
        std::string base = g_kUserDir.empty() ? std::string(".\\") : g_kUserDir;
        std::string path = base + apName;
        DWORD attrs = GetFileAttributesA(path.c_str());
        if (attrs == INVALID_FILE_ATTRIBUTES || (attrs & FILE_ATTRIBUTE_DIRECTORY))
            return false;
        if (path.size() + 1 > auiSize)
            return false;
        memcpy(acPath, path.c_str(), path.size() + 1);
        return true;
    }

    UInt32 ReadUserList(const char* apSection, const char* apKey, char* acOut, UInt32 auiSize, const char* apPath)
    {
        if (!acOut || auiSize < 2)
            return 0;
        acOut[0] = 0;
        acOut[1] = 0;
        std::vector<std::string> lines = ReadSectionLines(apPath, apSection);
        std::vector<std::string> out;
        for (size_t i = 0; i < lines.size(); i++)
        {
            std::string line = lines[i];
            if (!apKey || !*apKey)
            {
            // Bare-line mode: skip key=value entries, keep plain lines.
                if (line.find('=') != std::string::npos)
                    continue;
                Trim(line);
                if (!line.empty())
                    out.push_back(line);
                continue;
            }
            size_t eq = line.find('=');
            if (eq == std::string::npos)
                continue;
            std::string key = line.substr(0, eq);
            std::string val = line.substr(eq + 1);
            Trim(key);
            Trim(val);
            if (!KeyMatch(key.c_str(), apKey))
                continue;
            if (!val.empty())
                out.push_back(val);
        }
        return CopyList(out, acOut, auiSize);
    }
}  // namespace port

#endif
