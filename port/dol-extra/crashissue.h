/* "Report on GitHub" of the crash alert (docs/port/CRASH.md): turns a report.txt into
     - report_public.txt: the same report without paths, user, computer and personal names;
     - the address of GitHub's "new issue" page with title and text filled in.
   The repository is public, so everything that leaves this file goes through scrubLine(). Nothing
   is sent: the player reads the page and submits it (or not). No platform code here, so that
   tools/port/crashissue_test.cpp can check it on any machine. */
#pragma once
#include <ctype.h>
#include <string.h>

#include <string>
#include <vector>

namespace crashissue {

constexpr const char* kNewIssue = "https://github.com/Cenzo239/fe9-port/issues/new";
/* the whole address: ShellExecute takes 2083 characters, GitHub about 8000; a login page in
   between encodes it once more */
constexpr size_t kMaxUrl = 2000;

inline bool wordChar(char c) { return isalnum((unsigned char)c) || c == '_' || (unsigned char)c >= 0x80; }

/* where an absolute path starts in s (also ~/..., C:\..., \\server\...), or npos */
inline size_t findPath(const std::string& s) {
    for (size_t i = 0; i < s.size(); i++) {
        const char c = s[i], n = i + 1 < s.size() ? s[i + 1] : 0;
        const bool start = i == 0 || !(wordChar(s[i - 1]) || strchr("/\\.-)]", s[i - 1]));
        if (!start || !n) continue;
        if ((c == '/' || c == '~') && (wordChar(n) || n == '/' || n == '.' || n == '\\')) return i;
        if (c == '\\' && n == '\\') return i;
        if (isalpha((unsigned char)c) && n == ':' && i + 2 < s.size() && (s[i + 2] == '\\' || s[i + 2] == '/')) return i;
    }
    return std::string::npos;
}

/* A path can hold spaces and its end cannot be told, so the line ends where one starts. Only a
   Linux backtrace line ("/path/fe9_host(fn_...+0x1) [0x...]") keeps what follows its last slash. */
inline std::string scrubLine(std::string s, const std::vector<std::string>& names) {
    if (size_t p = findPath(s); p != std::string::npos) {
        const size_t slash = s.rfind('/');
        if (p == 0 && s[0] == '/' && s.back() == ']' && s.find("[0x", slash) != std::string::npos) s = s.substr(slash + 1);
        else s = s.substr(0, p) + "[path removed]";
    }
    for (const std::string& nm : names) {
        if (nm.size() < 3) continue;
        for (size_t i = 0; i + nm.size() <= s.size();) {
            size_t k = 0;
            while (k < nm.size() && tolower((unsigned char)s[i + k]) == tolower((unsigned char)nm[k])) k++;
            const bool hit = k == nm.size() && (i == 0 || !wordChar(s[i - 1])) && (i + k == s.size() || !wordChar(s[i + k]));
            if (!hit) { i++; continue; }
            s.replace(i, k, "[name]");
            i += 6;
        }
    }
    return s;
}

/* a full name ("Ada Lovelace") also counts part by part */
inline void addName(std::vector<std::string>& names, const char* s) {
    if (!s || !*s) return;
    names.push_back(s);
    std::string part;
    for (const char* p = s;; p++) {
        if (*p && !strchr(" ,.-", *p)) { part += *p; continue; }
        if (part.size() >= 3 && part != s) names.push_back(part);
        part.clear();
        if (!*p) break;
    }
}

inline std::vector<std::string> lines(const std::string& t) {
    std::vector<std::string> v;
    for (size_t p = 0; p < t.size();) {
        size_t e = t.find('\n', p);
        if (e == std::string::npos) e = t.size();
        std::string l = t.substr(p, e - p);
        if (!l.empty() && l.back() == '\r') l.pop_back();
        v.push_back(l);
        p = e + 1;
    }
    return v;
}

inline std::string publicReport(const std::string& report, const std::string& system, const std::vector<std::string>& names) {
    std::string out = "Copy of report.txt for a public bug report: paths and names removed.\n"
                      "New issue: " + std::string(kNewIssue) + "\nSystem: " + scrubLine(system, names) + "\n\n";
    for (const std::string& l : lines(report)) out += scrubLine(l, names) + "\n";
    return out;
}

inline std::string encode(const std::string& s) {
    static const char hex[] = "0123456789ABCDEF";
    std::string o;
    for (unsigned char c : s) {
        if (c < 0x80 && (isalnum(c) || strchr("-_.~", c))) o += (char)c;
        else { o += '%'; o += hex[c >> 4]; o += hex[c & 15]; }
    }
    return o;
}

/* the value of a "Key:   value" line of the report */
inline std::string field(const std::vector<std::string>& ls, const char* key) {
    const size_t n = strlen(key);
    for (const std::string& l : ls)
        if (!l.compare(0, n, key)) {
            size_t p = l.find_first_not_of(' ', n);
            return p == std::string::npos ? "" : l.substr(p);
        }
    return "";
}
/* at most n bytes, printable ASCII only (a cut must not split a character) */
inline std::string cut(const std::string& s, size_t n) {
    std::string o;
    for (char c : s) o += c >= 32 && c < 127 ? c : '?';
    return o.size() <= n ? o : o.substr(0, n - 3) + "...";
}

/* publicText: what publicReport() returned. attach: report_public.txt was written. */
inline std::string issueUrl(const std::string& publicText, const std::string& system, const std::vector<std::string>& names, bool attach) {
    const std::vector<std::string> ls = lines(publicText);
    const std::string what = field(ls, "What happened:");
    const std::string title = "Crash: " + (what.empty() ? std::string("(please describe)") : cut(what, 110));
    std::string body = "**What were you doing when it crashed?**\n\n\n\n**Details from the game**\n";
    auto item = [&](const char* name, const std::string& v, size_t n) {
        if (!v.empty()) body += std::string("- ") + name + ": " + cut(v, n) + "\n";
    };
    item("Error", what, 220);
    std::string state;
    for (const std::string& l : ls)
        if (!l.compare(0, 6, "frame ")) { state = l; break; }
    item("Game state", state, 100);
    item("System", scrubLine(system, names), 80);
    item("Build", field(ls, "Build time:"), 50);
    if (attach)
        body += "\nPlease drag `report_public.txt` from the report folder into this text (paths and names are removed). "
                "Please do not attach other files from that folder: they contain game data and your saves.\n";
    std::string url = std::string(kNewIssue) + "?title=" + encode(title) + "&body=" + encode(body);
    /* the call chain, as much of it as fits */
    const std::string open = encode("\n```\n"), close = encode("```\n");
    std::string chain;
    int n = 0;
    for (const std::string& l : ls) {
        if (l.compare(0, 3, "  #") || n == 12) continue;
        const std::string e = encode(cut(l.substr(2), 90) + "\n");
        if (url.size() + open.size() + chain.size() + e.size() + close.size() > kMaxUrl) break;
        chain += e;
        n++;
    }
    if (n) url += open + chain + close;
    return url;
}

}  // namespace crashissue
