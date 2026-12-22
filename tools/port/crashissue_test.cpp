/* Checks port/dol-extra/crashissue.h: nothing personal in the public report and the issue address.
   c++ -std=c++20 -Iport/dol-extra tools/port/crashissue_test.cpp -o /tmp/t && /tmp/t */
#include "crashissue.h"

#include <stdio.h>

static int bad;
static void eq(const std::string& got, const std::string& want) {
    if (got != want) bad++, printf("FAIL got  [%s]\n     want [%s]\n", got.c_str(), want.c_str());
}
static void absent(const std::string& t, const char* w) {
    std::string a = t, b = w;
    for (char& c : a) c = (char)tolower((unsigned char)c);
    for (char& c : b) c = (char)tolower((unsigned char)c);
    if (a.find(b) != std::string::npos) bad++, printf("FAIL holds \"%s\"\n", w);
}
static std::string decode(const std::string& s) {
    std::string o;
    for (size_t i = 0; i < s.size(); i++)
        if (s[i] == '%') o += (char)std::stoi(s.substr(i + 1, 2), nullptr, 16), i += 2;
        else o += s[i];
    return o;
}

int main() {
    std::vector<std::string> nm;
    crashissue::addName(nm, "adal");
    crashissue::addName(nm, "Ada Lovelace");
    crashissue::addName(nm, "Adas-PC");
    auto L = [&](const char* s) { return crashissue::scrubLine(s, nm); };
    eq(L("Program:       /Users/adal/My Games/x.app/fe9_host"), "Program:       [path removed]");
    eq(L("fe9: files from C:\\Users\\adal\\a b.iso"), "fe9: files from [path removed]");
    eq(L("disc = D:/Spiele/x.iso"), "disc = [path removed]");
    eq(L("at \\\\nas\\adal\\x"), "at [path removed]");
    eq(L("open '~/x y'"), "open '[path removed]");
    eq(L("file:///home/adal/x"), "file:[path removed]");
    eq(L("/tmp/.mount_a/fe9_host(fn_80121A98+0x10) [0x40001000]"), "fe9_host(fn_80121A98+0x10) [0x40001000]");
    eq(L("fe9: DVD read window/ctrlinfo.cms +0 0x38ac -> 0x836fc740"), "fe9: DVD read window/ctrlinfo.cms +0 0x38ac -> 0x836fc740");
    eq(L("arrays 1/2, vertex. phase 0 / 1"), "arrays 1/2, vertex. phase 0 / 1");
    eq(L("pad: Ada's Controller, ADAL, adalbert"), "pad: [name]'s Controller, [name], adalbert");
    eq(L("Lovelace on adas-pc"), "[name] on [name]");

    std::string rep = "Title\n\nWhat happened: a bad pointer & more at fn_80121A98+0x1c4\nProgram:       /home/adal/g/fe9_host\n"
                      "Build time:    1797970000 (unix time of the executable)\nframe 12, chapter id 1, turn 0, phase 0\n"
                      "Call chain (frame pointers)\n";
    for (int i = 0; i < 60; i++) rep += "  #" + std::to_string(i) + "  fn_80121A98_with_a_rather_long_name_to_fill_the_address+0x1c4\n";
    rep += "Last log lines\nfe9-app: user directory C:\\Users\\adal\\AppData\nfe9-app: hello Ada\n";
    const std::string pub = crashissue::publicReport(rep, "Linux x86_64", nm);
    const std::string url = crashissue::issueUrl(pub, "Linux x86_64", nm, true), txt = decode(url);
    for (const char* w : {"adal", "ada ", "Users", "/home", "AppData"}) absent(pub, w), absent(txt, w);
    if (url.size() > crashissue::kMaxUrl) bad++, printf("FAIL address has %zu characters\n", url.size());
    if (txt.find("```\n#0") == std::string::npos || txt.substr(txt.size() - 4) != "```\n") bad++, printf("FAIL call chain\n");
    if (txt.find("mem1") != std::string::npos) bad++, printf("FAIL names mem1.bin\n");
    /* the worst case for the fixed part: everything encoded to three characters */
    const std::string evil = "What happened: " + std::string(5000, '%') + "\nframe " + std::string(500, '&') + "\nBuild time: " + std::string(500, '&') + "\n";
    const std::string u2 = crashissue::issueUrl(evil, std::string(500, '&'), nm, true);
    if (u2.size() > 3500) bad++, printf("FAIL worst case has %zu characters\n", u2.size());
    const std::string none = crashissue::issueUrl(crashissue::publicReport("", "x", nm), "x", nm, false);
    if (none.find("report_public") != std::string::npos) bad++, printf("FAIL asks for a file that does not exist\n");
    printf("%s (address %zu characters, worst case %zu)\n", bad ? "FAILED" : "ok", url.size(), u2.size());
    return bad != 0;
}
